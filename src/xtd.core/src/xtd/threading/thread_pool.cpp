#include "../../../include/xtd/threading/thread_pool.hpp"
#include "../../../include/xtd/collections/concurrent/concurrent_dictionary.hpp"
#include "../../../include/xtd/collections/concurrent/concurrent_queue.hpp"
#include "../../../include/xtd/collections/generic/list.hpp"
#include "../../../include/xtd/threading/auto_reset_event.hpp"
#include "../../../include/xtd/threading/lock_guard.hpp"
#include "../../../include/xtd/threading/manual_reset_event.hpp"
#include "../../../include/xtd/threading/registered_wait_handle.hpp"
#include "../../../include/xtd/threading/semaphore.hpp"
#include "../../../include/xtd/threading/thread.hpp"
#include "../../../include/xtd/argument_out_of_range_exception.hpp"
#include "../../../include/xtd/environment.hpp"
#include "../../../include/xtd/optional.hpp"

using namespace xtd;
using namespace xtd::collections::concurrent;
using namespace xtd::collections::generic;
using namespace xtd::threading;

struct thread_pool::async_worker_item {
  wait_or_timer_callback callback;
  bool execute_only_once = true;
  int32 milliseconds_timeout_interval = timeout::infinite;
  any_object state;
  bool unregistered = false;
  wait_handle* wait_object = null;
};

struct thread_pool::user_worker_item {
  wait_callback callback;
  any_object state;
};

struct thread_pool::async_worker_thread {
  auto_reset_event run_event;
  ptr<async_worker_thread> self;
  xtd::optional<threading::thread> thread;
  ptr<async_worker_item> worker;
  
  async_worker_thread() = delete;
  async_worker_thread(const ptr<async_worker_item>& worker) : worker {worker} {
    thread = threading::thread {thread_start {*this, &async_worker_thread::thread_proc}};
    thread->name("xtd TP async worker");
    thread->is_background(true);
    thread->is_thread_pool_thread(true);
    thread->start();
  }
  
private:
  auto thread_proc() -> void;
};

struct thread_pool::user_worker_thread {
  ptr<user_worker_thread> self;
  xtd::ptr<threading::thread> thread;
  
  user_worker_thread() {
    thread = new_ptr<threading::thread>(thread_start {*this, &user_worker_thread::thread_proc});
    thread->name("xtd TP worker");
    thread->is_background(true);
    thread->is_thread_pool_thread(true);
  }
  
  auto start() -> void {
    thread->start();
  }
  
private:
  auto thread_proc() -> void;
};

template<typename worker_thread_t>
class thread_pool::workers {
public:
  [[nodiscard]] auto count() const noexcept -> usize {
    lock_guard lock {sync_root_};
    return worker_threads_.size();
  }
  
  [[nodiscard]] auto maximum_size() const noexcept -> usize {
    lock_guard lock {sync_root_};
    return maximum_size_;
  }
  
  [[nodiscard]] auto minimum_size() const noexcept -> usize {
    lock_guard lock {sync_root_};
    return minimum_size_;
  }
  
  auto maximum_size(usize value) noexcept -> workers& {
    lock_guard_(sync_root_) {
      maximum_size_ = value;
      if (minimum_size_ > value) minimum_size_ = value;
    }
    return *this;
  }
  
  auto minimum_size(usize value) noexcept -> workers& {
    lock_guard_(sync_root_) {
      minimum_size_ = value;
      if (maximum_size_ < value) maximum_size_ = value;
    }
    return *this;
  }
  
  auto add(const worker_thread_t& worker) -> void {
    lock_guard_(sync_root_) {
      worker_threads_.add(worker);
    }
  }
  
  auto remove(const worker_thread_t& worker) -> void {
    lock_guard_(sync_root_) {
      auto index = worker_threads_.index_of(worker);
      if (index != npos) worker_threads_.remove_at(index);
    }
  }
  
  auto try_remove_if_above_minimum(const worker_thread_t& worker) -> bool {
    lock_guard lock {sync_root_};
    if (worker_threads_.size() <= minimum_size_) return false;
    auto index = worker_threads_.index_of(worker);
    if (index == npos) return false;
    worker_threads_.remove_at(index);
    return true;
  }
  
  auto cancel() -> void {
    cancel(timeout::infinite);
  }
  
  auto cancel(int32 timeout) -> bool;
  
private:
  usize maximum_size_ = 1;
  usize minimum_size_ = 1;
  mutable object sync_root_;
  list<worker_thread_t> worker_threads_;
};

struct thread_pool::gate {
public:
  auto cancel() -> void {
    cancel(timeout::infinite);
  }
  
  auto cancel(int32 timeout) -> bool {
    lock_guard cancel_lock {cancel_sync_root};

    lock_guard_(sync_root) {
      cancelling_ = true;
      cancel_event.set();

      if (thread_) {
        thread_->is_background(false);
        thread_->is_thread_pool_thread(false);
        if (!thread_->join(timeout)) {
          thread_->is_background(true);
          thread_->is_thread_pool_thread(true);
          return false;
        }
        thread_.reset();
      }
    }

    if (!user_works.cancel(timeout)) return false;
    if (!async_works.cancel(timeout)) return false;

    lock_guard_(sync_root) {
      cancel_event.reset();
      cancelling_ = false;
    }
    return true;
  }
  
  auto refresh() -> void {
    create_thread();
    run_event.set();
  }
  
  auto register_async_item(const ptr<async_worker_item>& item) -> intptr {
    auto key = reinterpret_cast<intptr>(item.get());
    registered_items.try_add(key, item);
    return key;
  }
  
  auto unregister_async_item(intptr key, bool cancel_wait) -> bool {
    auto item = ptr<async_worker_item> {};
    if (!registered_items.try_remove(key, item)) return false;
    if (cancel_wait && item) {
      item->unregistered = true;
    }
    return true;
  }
  
  static auto get() -> gate& {
    static auto gate = thread_pool::gate {};
    return gate;
  }
  
  concurrent_queue<ptr<async_worker_item>> async_worker_items;
  concurrent_queue<ptr<user_worker_item>> user_worker_items;
  workers<ptr<thread_pool::async_worker_thread>> async_works;
  workers<ptr<thread_pool::user_worker_thread>> user_works;
  manual_reset_event cancel_event;
  semaphore async_worker_items_semaphore {0, int32_object::max_value};
  semaphore user_worker_items_semaphore {0, int32_object::max_value};
  
private:
  gate() {
    async_works.minimum_size(1);
    async_works.maximum_size(environment::processor_count());
    
    user_works.minimum_size(environment::processor_count());
    user_works.maximum_size(environment::processor_count() * 25);
    create_thread();
  }
  
  ~gate() {
    cancel();
  }
  
  auto create_thread() -> void {
    lock_guard_(sync_root) {
      if (cancelling_ || thread_) break;
      thread_ = thread {thread_start {*this, &thread_pool::gate::thread_proc}};
      thread_->name("xtd TP gate");
      thread_->is_background(true);
      thread_->is_thread_pool_thread(true);
      thread_->start();
    }
  }
  
  auto thread_proc() -> void;
  
  concurrent_dictionary<intptr, ptr<async_worker_item>> registered_items;
  auto_reset_event run_event;
  object cancel_sync_root;
  object sync_root;
  bool cancelling_ = false;
  xtd::optional<thread> thread_;
};

auto thread_pool::async_worker_thread::thread_proc() -> void {
  auto start_result = wait_handle::wait_any({&gate::get().cancel_event, &run_event});
  if (start_result != 0) {
    do {
      if (worker->unregistered) break;
      auto wait_result = wait_handle::wait_any({&gate::get().cancel_event, worker->wait_object}, worker->milliseconds_timeout_interval);
      if (wait_result == 0 || wait_result == 1 || worker->unregistered) break;
      
      worker->callback.invoke(worker->state, wait_result == wait_handle::wait_timeout);
    } while (!worker->execute_only_once && !worker->unregistered);
  }
  
  gate::get().unregister_async_item(reinterpret_cast<intptr>(worker.get()), false);
  if (self) {
    gate::get().async_works.remove(self);
    self.reset();
  }
  if (gate::get().async_worker_items.count() > 0)
    gate::get().refresh();
}

auto thread_pool::user_worker_thread::thread_proc() -> void {
  while (true) {
    auto wait_result = wait_handle::wait_any({&gate::get().cancel_event, &gate::get().user_worker_items_semaphore}, 1000);
    if (wait_result == 0) break;
    
    if (wait_result == wait_handle::wait_timeout) {
      if (self && gate::get().user_works.try_remove_if_above_minimum(self)) {
        self.reset();
        return;
      }
      continue;
    }
    
    auto worker_item = ptr<user_worker_item> {};
    if (gate::get().user_worker_items.try_dequeue(worker_item) && worker_item)
      worker_item->callback.invoke(worker_item->state);
  }
  
  if (self) {
    gate::get().user_works.remove(self);
    self.reset();
  }
}

template<typename worker_thread_t>
auto thread_pool::workers<worker_thread_t>::cancel(int32 timeout) -> bool {
  auto workers = list<worker_thread_t> {};

  lock_guard_(sync_root_)
    workers = worker_threads_;
  
  for (auto& worker_thread : workers) {
    if (!worker_thread->thread) continue;
    if (*worker_thread->thread == thread::current_thread()) continue;
    if (*worker_thread->thread == thread::main_thread()) continue;
    worker_thread->thread->is_background(false);
    worker_thread->thread->is_thread_pool_thread(false);
    if (!worker_thread->thread->join(timeout)) {
      worker_thread->thread->is_background(true);
      worker_thread->thread->is_thread_pool_thread(true);
      return false;
    }
    worker_thread->thread.reset();
  }
  
  lock_guard_(sync_root_) {
    worker_threads_.clear();
  }
  return true;
}

auto thread_pool::gate::thread_proc() -> void {
  while (true) {
    auto wait_result = wait_handle::wait_any({&gate::get().cancel_event, &run_event});
    if (wait_result == 0) return;
    
    while (user_works.count() < user_works.maximum_size()) {
      if (user_works.count() >= user_worker_items.count() && user_works.count() >= user_works.minimum_size()) break;
      auto worker_thread = new_ptr<user_worker_thread>();
      worker_thread->self = worker_thread;
      user_works.add(worker_thread);
      worker_thread->start();
    }
    
    while (async_worker_items.count() > 0 && async_works.count() < async_works.maximum_size()) {
      auto sem_result = wait_handle::wait_any({&gate::get().cancel_event, &async_worker_items_semaphore}, 0);
      if (sem_result == 0) return;
      if (sem_result == wait_handle::wait_timeout) break;
      
      auto worker_item = ptr<async_worker_item> {};
      if (!async_worker_items.try_dequeue(worker_item)) break;
      auto worker_thread = new_ptr<async_worker_thread>(worker_item);
      worker_thread->self = worker_thread;
      async_works.add(worker_thread);
      worker_thread->run_event.set();
    }
  }
}

auto thread_pool::close() -> void {
  join_all();
}

auto thread_pool::get_available_threads() noexcept -> std::tuple<xtd::usize, xtd::usize> {
  return std::make_tuple(gate::get().user_works.maximum_size() - gate::get().user_works.count(), gate::get().async_works.maximum_size() - gate::get().async_works.count());
}

auto thread_pool::get_available_threads(usize& worker_threads, usize& completion_port_threads) noexcept -> void {
  auto [w, c] = get_available_threads();
  worker_threads = w;
  completion_port_threads = c;
}

auto thread_pool::get_max_threads() noexcept -> std::tuple<xtd::usize, xtd::usize> {
  return std::make_tuple(gate::get().user_works.maximum_size(), gate::get().async_works.maximum_size());
}

auto thread_pool::get_max_threads(usize& worker_threads, usize& completion_port_threads) noexcept -> void {
  auto [w, c] = get_max_threads();
  worker_threads = w;
  completion_port_threads = c;
}

auto thread_pool::get_min_threads() noexcept -> std::tuple<xtd::usize, xtd::usize> {
  return std::make_tuple(gate::get().user_works.minimum_size(), gate::get().async_works.minimum_size());
}

auto thread_pool::get_min_threads(usize& worker_threads, usize& completion_port_threads) noexcept -> void {
  auto [w, c] = get_min_threads();
  worker_threads = w;
  completion_port_threads = c;
}

auto thread_pool::join_all() -> void {
  join_all(timeout::infinite);
}

auto thread_pool::join_all(int32 milliseconds_timeout) -> bool {
  return gate::get().cancel(milliseconds_timeout);
}

auto thread_pool::join_all(const time_span& timeout) -> bool {
  return join_all(as<int32>(timeout.total_milliseconds()));
}

auto thread_pool::queue_user_work_item(const wait_callback& callback) -> void {
  queue_user_work_item(callback, any_object {});
}

auto thread_pool::queue_user_work_item(const wait_callback& callback, const any_object& state) -> void {
  auto worker = new_ptr<user_worker_item>();
  worker->callback = callback;
  worker->state = state;
  gate::get().user_worker_items.enqueue(worker);
  gate::get().user_worker_items_semaphore.release();
  gate::get().refresh();
}

auto thread_pool::register_wait_for_single_object(wait_handle& wait_object, const wait_or_timer_callback& callback, const any_object& state, int32 milliseconds_timeout_interval, bool execute_only_once) -> registered_wait_handle {
  if (milliseconds_timeout_interval < -1) throw argument_out_of_range_exception {};
  auto result = registered_wait_handle {};
  auto worker = new_ptr<async_worker_item>();
  worker->callback = callback;
  worker->execute_only_once = execute_only_once;
  worker->milliseconds_timeout_interval = milliseconds_timeout_interval;
  worker->state = state;
  worker->wait_object = &wait_object;
  result.item_ = gate::get().register_async_item(worker);
  gate::get().async_worker_items.enqueue(worker);
  gate::get().async_worker_items_semaphore.release();
  gate::get().refresh();
  return result;
}

auto thread_pool::register_wait_for_single_object(wait_handle& wait_object, const wait_or_timer_callback& callback, const any_object& state, int64 milliseconds_timeout_interval, bool execute_only_once) -> registered_wait_handle {
  if (milliseconds_timeout_interval < -1) throw argument_out_of_range_exception {};
  return register_wait_for_single_object(wait_object, callback, state, as<int32>(milliseconds_timeout_interval), execute_only_once);
}

auto thread_pool::register_wait_for_single_object(wait_handle& wait_object, const wait_or_timer_callback& callback, const any_object& state, const time_span& timeout, bool execute_only_once) -> registered_wait_handle {
  return register_wait_for_single_object(wait_object, callback, state, as<int32>(timeout.total_milliseconds()), execute_only_once);
}

auto thread_pool::register_wait_for_single_object(wait_handle& wait_object, const wait_or_timer_callback& callback, const any_object& state, uint32 milliseconds_timeout_interval, bool execute_only_once) -> registered_wait_handle {
  return register_wait_for_single_object(wait_object, callback, state, as<int32>(milliseconds_timeout_interval), execute_only_once);
}

auto thread_pool::set_max_threads(usize worker_threads, usize completion_port_threads) -> bool {
  if (worker_threads < gate::get().user_works.minimum_size() || completion_port_threads < gate::get().async_works.minimum_size()) return false;
  gate::get().user_works.maximum_size(worker_threads == 0 ? 1 : worker_threads);
  gate::get().async_works.maximum_size(completion_port_threads == 0 ? 1 : completion_port_threads);
  gate::get().refresh();
  return true;
}

auto thread_pool::set_min_threads(usize worker_threads, usize completion_port_threads) -> bool {
  if (worker_threads > gate::get().user_works.maximum_size() || completion_port_threads > gate::get().async_works.maximum_size()) return false;
  gate::get().user_works.minimum_size(worker_threads == 0 ? 1 : worker_threads);
  gate::get().async_works.minimum_size(completion_port_threads == 0 ? 1 : completion_port_threads);
  gate::get().refresh();
  return true;
}

// The two following definitions are moved from registered_wait_handle.cpp file :
auto registered_wait_handle::unregister() -> bool {
  if (item_ == 0) return false;
  auto res = thread_pool::gate::get().unregister_async_item(item_, true);
  item_ = 0;
  return res;
}

auto registered_wait_handle::unregister(wait_handle& wait_object) -> bool {
  if (!unregister()) return false;
  return wait_object.signal();
}

#include <xtd/threading/thread_pool>
#include <xtd/threading/auto_reset_event>
#include <xtd/threading/interlocked>
#include <xtd/threading/manual_reset_event>
#include <xtd/threading/mutex>
#include <xtd/threading/thread>
#include <xtd/argument_out_of_range_exception>
#include <xtd/environment>
#include <xtd/time_span>
#include <xtd/tunit/assert>
#include <xtd/tunit/string_assert>
#include <xtd/tunit/test_class_attribute>
#include <xtd/tunit/test_method_attribute>

using namespace xtd;
using namespace xtd::threading;
using namespace xtd::tunit;

namespace xtd::threading::tests {
  class test_class_(thread_pool_tests) {
    auto test_method_(get_available_threads) {
      xtd::usize available_worker_threads = 0;
      xtd::usize available_completion_port_threads = 0;
      thread_pool::get_available_threads(available_worker_threads, available_completion_port_threads);
      
      auto [tuple_worker, tuple_completion] = thread_pool::get_available_threads();
      assert::are_equal(available_worker_threads, tuple_worker);
      assert::are_equal(available_completion_port_threads, tuple_completion);
      assert::is_greater_or_equal(available_worker_threads, 1_z);
    }
    
    auto test_method_(get_max_threads) {
      xtd::usize max_worker_threads = 0;
      xtd::usize max_completion_port_threads = 0;
      thread_pool::get_max_threads(max_worker_threads, max_completion_port_threads);
      assert::are_equal(environment::processor_count() * 25, max_worker_threads);
      assert::are_equal(environment::processor_count(), max_completion_port_threads);
      
      auto [tuple_worker, tuple_completion] = thread_pool::get_max_threads();
      assert::are_equal(max_worker_threads, tuple_worker);
      assert::are_equal(max_completion_port_threads, tuple_completion);
    }
    
    auto test_method_(set_max_threads) {
      auto [orig_worker, orig_completion] = thread_pool::get_max_threads();
      auto [min_worker, min_completion] = thread_pool::get_min_threads();
      
      // Valeurs valides (>= min_threads)
      assert::is_true(thread_pool::set_max_threads(min_worker + 10, min_completion + 5));
      auto [new_worker, new_completion] = thread_pool::get_max_threads();
      assert::are_equal(min_worker + 10, new_worker);
      assert::are_equal(min_completion + 5, new_completion);
      
      // Valeurs invalides (< min_threads)
      if (min_worker > 0)
        assert::is_false(thread_pool::set_max_threads(min_worker - 1, min_completion));
      
      // Restauration des valeurs d'origine
      assert::is_true(thread_pool::set_max_threads(orig_worker, orig_completion));
    }
    
    auto test_method_(get_min_threads) {
      xtd::usize min_worker_threads = 0;
      xtd::usize min_completion_port_threads = 0;
      thread_pool::get_min_threads(min_worker_threads, min_completion_port_threads);
      assert::are_equal(environment::processor_count(), min_worker_threads);
      assert::are_equal(1_z, min_completion_port_threads);
      
      auto [tuple_worker, tuple_completion] = thread_pool::get_min_threads();
      assert::are_equal(min_worker_threads, tuple_worker);
      assert::are_equal(min_completion_port_threads, tuple_completion);
    }
    
    auto test_method_(set_min_threads) {
      auto [orig_worker, orig_completion] = thread_pool::get_min_threads();
      auto [max_worker, max_completion] = thread_pool::get_max_threads();
      
      // Valeurs valides (<= max_threads)
      assert::is_true(thread_pool::set_min_threads(2, 2));
      auto [new_worker, new_completion] = thread_pool::get_min_threads();
      assert::are_equal(2_z, new_worker);
      assert::are_equal(2_z, new_completion);
      
      // Valeurs invalides (> max_threads)
      assert::is_false(thread_pool::set_min_threads(max_worker + 1, max_completion));
      assert::is_false(thread_pool::set_min_threads(max_worker, max_completion + 1));
      
      // Restauration des valeurs d'origine
      assert::is_true(thread_pool::set_min_threads(orig_worker, orig_completion));
    }
    
    auto test_method_(queue_user_work_item_one) {
      auto count = 0;
      thread_pool::queue_user_work_item([&] mutable {
        interlocked::increment(count);
      });
      thread::sleep(5);
      thread_pool::close();
      assert::are_equal(1, count);
    }
    
    auto test_method_(queue_user_work_item_with_state) {
      auto result = 0;
      thread_pool::queue_user_work_item([&](const any_object& state) {
        result = as<int32>(state);
      }, 42);
      thread::sleep(10);
      thread_pool::close();
      assert::are_equal(42, result);
    }
    
    auto test_method_(queue_user_work_item_is_background_thread) {
      auto is_bg = false;
      auto is_pool = false;
      thread_pool::queue_user_work_item([&] {
        is_bg = thread::current_thread().is_background();
        is_pool = thread::current_thread().is_thread_pool_thread();
      });
      thread::sleep(10);
      thread_pool::close();
      assert::is_true(is_bg);
      assert::is_true(is_pool);
    }
    
    auto test_method_(queue_user_work_item_after_close) {
      auto count = 0;
      auto action = wait_callback {[&] {
        interlocked::increment(count);
      }};
      thread_pool::queue_user_work_item(action);
      thread::sleep(5);
      thread_pool::close();
      thread_pool::queue_user_work_item(action);
      thread::sleep(5);
      thread_pool::close();
      assert::are_equal(2, count);
    }
    
    auto test_method_(queue_user_work_item_min_thread) {
      xtd::usize min_worker_threads = 0;
      xtd::usize min_completion_port_threads = 0;
      thread_pool::get_min_threads(min_worker_threads, min_completion_port_threads);
      auto count = 0;
      auto action = wait_callback {[&] {
        interlocked::increment(count);
      }};
      for (auto index = 0_z; index < min_worker_threads; ++index)
        thread_pool::queue_user_work_item(action);
      thread::sleep(5);
      thread_pool::close();
      assert::are_equal(min_worker_threads, as<xtd::usize>(count));
    }
    
    auto test_method_(join_all) {
      auto started = auto_reset_event {};
      auto completed = false;
      thread_pool::queue_user_work_item([&] {
        started.set();
        thread::sleep(20);
        completed = true;
      });
      started.wait_one();
      thread_pool::join_all();
      assert::is_true(completed);
    }
    
    /*
    auto test_method_(join_all_with_timeout_milliseconds) {
      auto started = auto_reset_event {};
      auto done_event = auto_reset_event {};
      thread_pool::queue_user_work_item([&] {
        started.set();
        done_event.wait_one(200);
      });
      
      started.wait_one();
      assert::is_false(thread_pool::join_all(10));
      
      done_event.set();
      assert::is_true(thread_pool::join_all(500));
    }
    
    auto test_method_(join_all_with_timeout_time_span) {
      auto started = auto_reset_event {};
      auto done_event = auto_reset_event {};
      thread_pool::queue_user_work_item([&] {
        started.set();
        done_event.wait_one(200);
      });
      
      started.wait_one();
      assert::is_false(thread_pool::join_all(time_span::from_milliseconds(10)));
      
      done_event.set();
      assert::is_true(thread_pool::join_all(time_span::from_milliseconds(500)));
    }
    
    auto test_method_(register_wait_for_single_object_signaled) {
      auto wait_event = auto_reset_event {false};
      auto callback_done = auto_reset_event {false};
      auto was_timed_out = true;
      auto received_state = string::empty_string;
      
      auto handle = thread_pool::register_wait_for_single_object(wait_event, [&](const any_object& state, bool timed_out) {
        was_timed_out = timed_out;
        received_state = as<string>(state);
        callback_done.set();
      }, "test_state"_s, 1000, true);
      
      wait_event.set();
      assert::is_true(callback_done.wait_one(500));
      assert::is_false(was_timed_out);
      assert::are_equal("test_state", received_state);
      handle.unregister(wait_event);
      thread_pool::close();
    }
    
    auto test_method_(register_wait_for_single_object_timeout) {
      auto wait_event = auto_reset_event {false};
      auto callback_done = auto_reset_event {false};
      auto was_timed_out = false;
      
      auto handle = thread_pool::register_wait_for_single_object(wait_event, [&](const any_object& state, bool timed_out) {
        was_timed_out = timed_out;
        callback_done.set();
      }, nullptr, time_span::from_milliseconds(20), true);
      
      assert::is_true(callback_done.wait_one(500));
      assert::is_true(was_timed_out);
      handle.unregister(wait_event);
      thread_pool::close();
    }
    
    auto test_method_(register_wait_for_single_object_repeating) {
      auto wait_event = auto_reset_event {false};
      auto count = 0;
      
      auto handle = thread_pool::register_wait_for_single_object(wait_event, [&](const any_object& state, bool timed_out) {
        if (!timed_out)
          interlocked::increment(count);
      }, nullptr, 1000_u32, false);
      
      wait_event.set();
      thread::sleep(15);
      wait_event.set();
      thread::sleep(15);
      wait_event.set();
      thread::sleep(15);
      
      handle.unregister(wait_event);
      thread_pool::close();
      assert::are_equal(3, count);
    }
    
    auto test_method_(register_wait_for_single_object_invalid_timeout) {
      auto wait_event = auto_reset_event {false};
      auto dummy_callback = wait_or_timer_callback {[](const any_object&, bool) {}};
      
      assert::throws<argument_out_of_range_exception>([&] {
        thread_pool::register_wait_for_single_object(wait_event, dummy_callback, nullptr, -2, true);
      });
      assert::throws<argument_out_of_range_exception>([&] {
        thread_pool::register_wait_for_single_object(wait_event, dummy_callback, nullptr, -2_s64, true);
      });
      assert::throws<argument_out_of_range_exception>([&] {
        thread_pool::register_wait_for_single_object(wait_event, dummy_callback, nullptr, time_span::from_milliseconds(-2), true);
      });
    }
     */
  };
}

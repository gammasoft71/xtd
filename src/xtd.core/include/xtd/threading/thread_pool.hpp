/// @file
/// @brief Contains xtd::threading::thread_pool class.
/// @copyright Copyright (c) 2026 Gammasoft. All rights reserved.
#pragma once
#include "registered_wait_handle.hpp"
#include "semaphore.hpp"
#include "thread.hpp"
#include "wait_callback.hpp"
#include "wait_or_timer_callback.hpp"
#include "../core_export.hpp"
#include "../new_ptr.hpp"
#include "../static.hpp"
#include "../time_span.hpp"
#include "../types.hpp"

/// @brief The xtd namespace contains all fundamental classes to access Hardware, Os, System, and more.
namespace xtd {
  /// @brief The xtd::threading namespace provides classes and interfaces that enable multithreaded programming. In addition to classes for synchronizing thread activities and access to data ( xtd::threading::mutex, xtd::threading::monitor, xtd::threading::interlocked, xtd::threading::auto_reset_event, and so on), this namespace includes a xtd::threading::thread_pool class that allows you to use a pool of system-supplied threads, and a xtd::threading::timer class that executes callback methods on thread pool threads.
  namespace threading {
    /// @brief Provides a pool of threads that can be used to execute tasks, post work items, process asynchronous I/O, wait on behalf of other threads, and process timers.
    /// ```cpp
    /// class core_export_ thread_pool static_
    /// ```
    /// @par Inheritance
    /// xtd::static_object → xtd::threading::thread_pool
    /// @par Header
    /// ```cpp
    /// #include <xtd/threading/thread_pool>
    /// ```
    /// @par Namespace
    /// xtd::threading
    /// @par Library
    /// xtd.core
    /// @ingroup xtd_core threading
    /// @par Examples
    /// In the following example, the main application thread queues a method named ThreadProc to execute on a thread pool thread, sleeps for one second, and then exits. The ThreadProc method simply displays a message.
    /// @include thread_pool.cpp
    /// If you comment out the call to the xtd::threading::thread::sleep method, the main thread exits before method runs on the thread pool thread. The thread pool uses background threads, which do not keep the application running if all foreground threads have terminated. (This is a simple example of a race condition.)
    /// @remarks Many applications create threads that spend a great deal of time in the sleeping state, waiting for an event to occur. Other threads might enter a sleeping state only to be awakened periodically to poll for a change or update status information. The thread pool enables you to use threads more efficiently by providing your application with a pool of worker threads that are managed by the system. Examples of operations that use thread pool threads include the following:
    /// * When you create a xtd::threading::task::task or xtd::threading::task::task < result_t > object to perform some task asynchronously, by default the task is scheduled to run on a thread pool thread.
    /// * Asynchronous timers use the thread pool. Thread pool threads execute callbacks from the xtd::threading::timer class and raise events from the xtd::timers::timer class.
    /// * When you use registered wait handles, a system thread monitors the status of the wait handles. When a wait operation completes, a worker thread from the thread pool executes the corresponding callback function.
    /// * When you call the xtd::threading::thread_pool::queue_user_work_item method to queue a method for execution on a thread pool thread. You do this by passing the method a xtd::threading::wait_callback delegate. The delegate has the signature @verbatom using wait_callback = action<const xtd::any_object&> @endverbatim where state is an object that contains data to be used by the delegate. The actual data can be passed to the delegate by calling the xtd::threading::thread_pool::queue_user_work_item(xtd::threading::wait_callback, const xtd::any_object&) method.
    /// @note The threads in the managed thread pool are background threads. That is, their xtd::threading::thread::is_background properties are `true`. This means that a xtd::threading::thread_pool thread will not keep an application running after all foreground threads have exited.
    /// @remarks You can also queue work items that are not related to a wait operation to the thread pool. To request that a work item be handled by a thread in the thread pool, call the xtd::threading::thread_pool::queue_user_work_item method. This method takes as a parameter a reference to the method or delegate that will be called by the thread selected from the thread pool. There is no way to cancel a work item after it has been queued.
    /// @remarks Timer-queue timers and registered wait operations also use the thread pool. Their callback functions are queued to the thread pool.
    /// @remarks There is one thread pool per process.The default size of the thread pool for a process depends on several factors, such as the size of the virtual address space. A process can call the xtd::threading::thread_pool::gt_max_threads method to determine the number of threads. The number of threads in the thread pool can be changed by using the xtd::threading::thread_pool::set_max_threads method. Each thread uses the default stack size and runs at the default priority.
    /// @remarks The thread pool provides new worker threads or I/O completion threads on demand until it reaches the maximum for each category. When a maximum is reached, the thread pool can create additional threads in that category or wait until some tasks complete. The thread pool creates and destroys worker threads in order to optimize throughput, which is defined as the number of tasks that complete per unit of time. Too few threads might not make optimal use of available resources, whereas too many threads could increase resource contention.
    /// @note When demand is low, the actual number of thread pool threads can fall below the minimum values.
    /// @remarks You can use the xtd::threading::thread_pool::get_min_threads method to obtain these minimum values.
    /// @warning You can use the xtd::threading::thread_pool::set_min_threads method to increase the minimum number of threads. However, unnecessarily increasing these values can cause performance problems. If too many tasks start at the same time, all of them might appear to be slow. In most cases the thread pool will perform better with its own algorithm for allocating threads.
    class core_export_ thread_pool static_ {
      friend class registered_wait_handle;
      
      struct static_data;
      
      template<typename callback_t>
      class thread_item : public object {
        struct sdata {
          sdata() = default;
          sdata(sdata&&) = default;
          sdata(const sdata&) = default;
          sdata& operator =(sdata&&) = default;
          sdata& operator =(const sdata&) = default;
          sdata(const callback_t& callback) : callback {callback} {}
          sdata(const callback_t& callback, const xtd::any_object& state) : callback {callback}, state {state} {}
          sdata(const callback_t& callback, const xtd::any_object& state, wait_handle* wait_object, int32 milliseconds_timeout_interval, bool execute_only_once) : callback {callback}, state {state}, wait_object {wait_object}, milliseconds_timeout_interval {milliseconds_timeout_interval}, execute_only_once {execute_only_once} {}
          
          callback_t callback;
          xtd::any_object state;
          wait_handle* wait_object = null;
          int32 milliseconds_timeout_interval;
          bool execute_only_once = true;
          bool unregistered = false;
        };
        
      public:
        thread_item() = default;
        thread_item(thread_item&&) = default;
        thread_item(const thread_item& other) {*data = *other.data;}
        thread_item& operator =(thread_item&&) = default;
        thread_item& operator =(const thread_item& other) {*data = *other.data; return *this;}
        thread_item(const callback_t& callback) : data {xtd::new_ptr<sdata>(callback)} {}
        thread_item(const callback_t& callback, const xtd::any_object& state) : data {xtd::new_ptr<sdata>(callback, state)} {}
        thread_item(const callback_t& callback, const xtd::any_object& state, wait_handle& wait_object, int32 milliseconds_timeout_interval, bool execute_only_once) : data {xtd::new_ptr<sdata>(callback, state, &wait_object, milliseconds_timeout_interval, execute_only_once)} {}
        
        [[nodiscard]] auto execute_only_once() const noexcept -> bool {return data->execute_only_once;}
        [[nodiscard]] auto milliseconds_timeout_interval() const noexcept -> int32 {return data->milliseconds_timeout_interval;}
        [[nodiscard]] auto unregistered() const noexcept -> bool {return data->unregistered;}
        auto unregistered(bool value) noexcept -> void {data->unregistered = value;}
        auto wait_object() noexcept -> wait_handle* {return data->wait_object;}
        
        auto run() -> void {data->callback(data->state);}
        auto run(bool timeout) -> void {data->callback(data->state, timeout);}
        
      private:
        ptr<sdata> data = xtd::new_ptr<sdata>();
      };
      
      using thread_pool_item = thread_item<wait_callback>;
      using thread_pool_asynchronous_io_item = thread_item<wait_or_timer_callback>;
      using thread_pool_item_collection = xtd::collections::generic::list<thread_pool_item>;
      using thread_pool_asynchronous_io_item_collection = xtd::collections::generic::list<thread_pool_asynchronous_io_item>;
      
    public:
      /// @name Public Static Methods
      
      /// @{
      /// @brief Close all resources and worker threads.
      /// @remarks The close method waits for the end of running worker threads, but will not wait for unstarted worker threads.
      /// @remarks You can use this method to ensure that all pending threads are closed, and that resources are also closed.
      /// @remarks #startup_calls xtd::thread_pool::close method.
      /// @remarks xtd::threading::thread::join_all, xtd::threading::thread::join_all(int32), xtd::threading::thread::join_all(const xtd::time_span&) methods call xtd::threading::thread_pool::close method too.
      static auto close() -> void;
      
      /// @brief Retrieves the difference between the maximum number of thread pool threads returned by the GetMaxThreads method, and the number currently active.
      /// @return worker_threads The number of available worker threads and completion_port_threads The number of available asynchronous I/O threads.
      /// @remarks When xtd::threading::thread_pool::get_available_threads returns, the variable specified by worker_threads contains the number of additional worker threads that can be started, and the variable specified by completion_port_threads contains the number of additional asynchronous I/O threads that can be started.
      [[nodiscard]] static auto get_available_threads() -> std::tuple<xtd::usize, xtd::usize>;
      /// @brief Retrieves the difference between the maximum number of thread pool threads returned by the GetMaxThreads method, and the number currently active.
      /// @param worker_threads The number of available worker threads
      /// @param completion_port_threads The number of available asynchronous I/O threads.
      /// @remarks When xtd::threading::thread_pool::get_available_threads returns, the variable specified by worker_threads contains the number of additional worker threads that can be started, and the variable specified by completion_port_threads contains the number of additional asynchronous I/O threads that can be started.
      static auto get_available_threads(xtd::usize& worker_threads, xtd::usize& completion_port_threads) -> void;


      /// @brief Retrieves the number of requests to the thread pool that can be active concurrently. All requests above that number remain queued until thread pool threads become available.
      /// @param worker_threads The maximum number of worker threads in the thread pool.
      /// @param completion_port_threads The maximum number of asynchronous I/O threads in the thread pool.
      /// @remarks When GetMaxThreads returns, the variable specified by worker_threads contains the maximum number of worker threads allowed in the thread pool, and the variable specified by completion_port_threads contains the maximum number of asynchronous I/O threads allowed in the thread pool.
      /// @remarks You can use the xtd::threading::thread_pool::get_available_threads method to determine the actual number of threads in the thread pool at any given time.
      /// @remarks You can use the xtd::threading::thread_pool::set_max_threads to set the maximum number of worker threads and asynchronous I/O threads in the thread pool.
      [[nodiscard]] static auto get_max_threads() -> std::tuple<xtd::usize, xtd::usize>;
      /// @brief Retrieves the number of requests to the thread pool that can be active concurrently. All requests above that number remain queued until thread pool threads become available.
      /// @param worker_threads The maximum number of worker threads in the thread pool.
      /// @param completion_port_threads The maximum number of asynchronous I/O threads in the thread pool.
      /// @remarks When GetMaxThreads returns, the variable specified by worker_threads contains the maximum number of worker threads allowed in the thread pool, and the variable specified by completion_port_threads contains the maximum number of asynchronous I/O threads allowed in the thread pool.
      /// @remarks You can use the xtd::threading::thread_pool::get_available_threads method to determine the actual number of threads in the thread pool at any given time.
      /// @remarks You can use the xtd::threading::thread_pool::set_max_threads to set the maximum number of worker threads and asynchronous I/O threads in the thread pool.
      static auto get_max_threads(xtd::usize& worker_threads, xtd::usize& completion_port_threads) -> void;
      
      /// @brief Retrieves the number of idle threads the thread pool maintains in anticipation of new requests. Always 0 for both.
      /// @param worker_threads The maximum number of worker threads in the thread pool.
      /// @param completion_port_threads The maximum number of asynchronous I/O threads in the thread pool.
      [[nodiscard]] static auto get_min_threads() -> std::tuple<xtd::usize, xtd::usize>;
      /// @brief Retrieves the number of idle threads the thread pool maintains in anticipation of new requests. Always 0 for both.
      /// @param worker_threads The maximum number of worker threads in the thread pool.
      /// @param completion_port_threads The maximum number of asynchronous I/O threads in the thread pool.
      static auto get_min_threads(xtd::usize& worker_threads, xtd::usize& completion_port_threads) -> void;
      
      /// @brief Join all resources and worker threads.
      /// @remarks The join_all method waits for the end of running worker threads, but will not wait for unstarted worker threads.
      /// @remarks You can use this method to ensure that all pending threads are closed, and that resources are also closed.
      /// @remarks #startup_calls xtd::thread_pool::close method.
      /// @remarks xtd::threading::thread::join_all, xtd::threading::thread::join_all(int32), xtd::threading::thread::join_all(const xtd::time_span&) methods call xtd::threading::thread_pool::close method too.
      static auto join_all() -> void;
      /// @brief Join all resources and worker threads.
      /// @param milliseconds_timeout The number of milliseconds to wait for all threads to terminate.
      /// @return `true` if all threads have terminated; `false` if all threads have not terminated after the amount of time specified by the timeout parameter has elapsed.
      /// @remarks If one or more threads are not joinable, they will be skipped.
      /// @remarks You can use this method to ensure that all pending threads are closed, and that resources are also closed.
      static auto join_all(int32 milliseconds_timeout) -> bool;
      /// @brief Join all resources and worker threads.
      /// @param timeout A xtd::time_span set to the amount of time to wait for all threads to terminate.
      /// @return `true` if all threads have terminated; `false` if all threads have not terminated after the amount of time specified by the timeout parameter has elapsed.
      /// @remarks If one or more threads are not joinable, they will be skipped.
      /// @remarks You can use this method to ensure that all pending threads are closed, and that resources are also closed.
      static auto join_all(const time_span& timeout) -> bool;
      
      /// @brief Queues a method for execution. The method executes when a thread pool thread becomes available.
      /// @param callback A pointer function that represents the method to be executed.
      static auto queue_user_work_item(const wait_callback& callback) -> void;
      /// @brief Queues a method for execution. The method executes when a thread pool thread becomes available.
      /// @param callback A pointer function that represents the method to be executed.
      /// @param state An object containing data to be used by the method.
      static auto queue_user_work_item(const wait_callback& callback, const xtd::any_object& state) -> void;
      
      /// @cond
      template<typename callback_t>
      static auto queue_user_work_item(callback_t callback) -> void {queue_user_work_item(wait_callback {callback});}
      template<typename callback_t>
      static auto queue_user_work_item(callback_t callback, const xtd::any_object& state) -> void {queue_user_work_item(wait_callback {callback}, state);}
      /// @endcond
      
      /// @brief Registers a delegate to wait for a xtd::threading::wait_handle, specifying a 32-bit signed integer for the time-out in milliseconds.
      /// @param wait_object The xtd::threading::wait_handle to register. Use a xtd::threading::wait_handle other than Mutex
      /// @param callback A pointer function to call when the wait_object parameter is signaled.
      /// @param state The object that is passed to the callback.
      /// @param milliseconds_timeout_interval The time-out in milliseconds. If the milliseconds_timeout_interval parameter is 0 (zero), the function tests the object's state and returns immediately. If milliseconds_timeout_interval is -1, the function's time-out interval never elapses.
      /// @param execute_only_once `true` to indicate that the thread will no longer wait on the wait_object parameter after the callback has been called; `false` to indicate that the timer is reset every time the wait operation completes until the wait is unregistered.
      /// @return registered_wait_handle The xtd::threading::registered_wait_handle that encapsulates the native handle.
      /// @exception xtd::argument_out_of_range_exception The milliseconds_timeout_interval parameter is less than -1.
      static auto register_wait_for_single_object(wait_handle& wait_object, const wait_or_timer_callback& callback, const xtd::any_object& state, int32 milliseconds_timeout_interval, bool execute_only_once) -> registered_wait_handle;
      /// @brief Registers a delegate to wait for a xtd::threading::wait_handle, specifying a 32-bit signed integer for the time-out in milliseconds.
      /// @param wait_object The xtd::threading::wait_handle to register. Use a xtd::threading::wait_handle other than Mutex
      /// @param callback A pointer function to call when the wait_object parameter is signaled.
      /// @param state The object that is passed to the callback.
      /// @param milliseconds_timeout_interval The time-out in milliseconds. If the milliseconds_timeout_interval parameter is 0 (zero), the function tests the object's state and returns immediately. If milliseconds_timeout_interval is -1, the function's time-out interval never elapses.
      /// @param execute_only_once `true` to indicate that the thread will no longer wait on the wait_object parameter after the callback has been called; `false` to indicate that the timer is reset every time the wait operation completes until the wait is unregistered.
      /// @return registered_wait_handle The xtd::threading::registered_wait_handle that encapsulates the native handle.
      /// @exception xtd::argument_out_of_range_exception The milliseconds_timeout_interval parameter is less than -1.
      static auto register_wait_for_single_object(wait_handle& wait_object, const wait_or_timer_callback& callback, const xtd::any_object& state, int64 milliseconds_timeout_interval, bool execute_only_once) -> registered_wait_handle;
      /// @brief Registers a delegate to wait for a xtd::threading::wait_handle, specifying a 32-bit signed integer for the time-out in milliseconds.
      /// @param wait_object The xtd::threading::wait_handle to register. Use a xtd::threading::wait_handle other than Mutex
      /// @param callback A pointer function to call when the wait_object parameter is signaled.
      /// @param state The object that is passed to the callback.
      /// @param timeout The time-out represented by a time_span.If timeout is 0 (zero), the function tests the object's state and returns immediately.If timeout is -1, the function's time-out interval never elapses.
      /// @param execute_only_once `true` to indicate that the thread will no longer wait on the wait_object parameter after the callback has been called; `false` to indicate that the timer is reset every time the wait operation completes until the wait is unregistered.
      /// @return registered_wait_handle The xtd::threading::registered_wait_handle that encapsulates the native handle.
      /// @exception xtd::argument_out_of_range_exception The milliseconds_timeout_interval parameter is less than -1.
      static auto register_wait_for_single_object(wait_handle& wait_object, const wait_or_timer_callback& callback, const xtd::any_object& state, const time_span& timeout, bool execute_only_once) -> registered_wait_handle;
      /// @brief Registers a delegate to wait for a xtd::threading::wait_handle, specifying a 32-bit signed integer for the time-out in milliseconds.
      /// @param wait_object The xtd::threading::wait_handle to register. Use a xtd::threading::wait_handle other than Mutex
      /// @param callback A pointer function to call when the wait_object parameter is signaled.
      /// @param state The object that is passed to the callback.
      /// @param milliseconds_timeout_interval The time-out in milliseconds. If the milliseconds_timeout_interval parameter is 0 (zero), the function tests the object's state and returns immediately. If milliseconds_timeout_interval is -1, the function's time-out interval never elapses.
      /// @param execute_only_once `true` to indicate that the thread will no longer wait on the wait_object parameter after the callback has been called; `false` to indicate that the timer is reset every time the wait operation completes until the wait is unregistered.
      /// @return registered_wait_handle The xtd::threading::registered_wait_handle that encapsulates the native handle.
      /// @exception xtd::argument_out_of_range_exception The milliseconds_timeout_interval parameter is less than -1.
      static auto register_wait_for_single_object(wait_handle& wait_object, const wait_or_timer_callback& callback, const xtd::any_object& state, uint32 milliseconds_timeout_interval, bool execute_only_once) -> registered_wait_handle;
      
      /// @cond
      template<typename callback_t>
      static auto register_wait_for_single_object(wait_handle& wait_object, callback_t callback, const xtd::any_object& state, int32 milliseconds_timeout_interval, bool execute_only_once) -> registered_wait_handle {return register_wait_for_single_object(wait_object, wait_or_timer_callback {callback}, state, milliseconds_timeout_interval, execute_only_once);}
      template<typename callback_t>
      static auto register_wait_for_single_object(wait_handle& wait_object, callback_t callback, const xtd::any_object& state, int64 milliseconds_timeout_interval, bool execute_only_once) -> registered_wait_handle {return register_wait_for_single_object(wait_object, wait_or_timer_callback {callback}, state, milliseconds_timeout_interval, execute_only_once);}
      template<typename callback_t>
      static auto register_wait_for_single_object(wait_handle& wait_object, callback_t callback, const xtd::any_object& state, const time_span& timeout, bool execute_only_once) -> registered_wait_handle {return register_wait_for_single_object(wait_object, wait_or_timer_callback {callback}, state, timeout, execute_only_once);}
      template<typename callback_t>
      static auto register_wait_for_single_object(wait_handle& wait_object, callback_t callback, const xtd::any_object& state, uint32 milliseconds_timeout_interval, bool execute_only_once) -> registered_wait_handle {return register_wait_for_single_object(wait_object, wait_or_timer_callback {callback}, state, milliseconds_timeout_interval, execute_only_once);}
      /// @endcond
      
      /// @brief Sets the number of requests to the thread pool that can be active concurrently. All requests above that number remain queued until thread pool threads become available.
      /// @param worker_threads The maximum number of worker threads in the thread pool.
      /// @param completion_port_threads The maximum number of asynchronous I/O threads in the thread pool.
      /// @return `true` if the change is successful; otherwise, `false`.
      static auto set_max_threads(xtd::usize worker_threads, xtd::usize completion_port_threads) -> bool;
      
      /// @brief Sets the number of idle threads the thread pool maintains in anticipation of new requests.
      /// @param worker_threads The new minimum number of idle worker threads to be maintained by the thread pool.
      /// @param completion_port_threads The new minimum number of idle asynchronous I/O threads to be maintained by the thread pool.
      /// @return `true` if the change is successful; otherwise, `false`.
      static auto set_min_threads(xtd::usize worker_threads, xtd::usize completion_port_threads) -> bool;
      /// @}
      
    private:
      friend class xtd::threading::thread;
      static auto asynchronous_io_run() -> void;
      static auto create_thread() -> void;
      static auto create_asynchronous_io_thread() -> void;
      static auto initialize_min_threads() -> void;
      static auto initialize_min_asynchronous_io_threads() -> void;
      static auto join_all_threads(int32 milliseconds_timeout) -> bool;
      static auto join_all_asynchronous_io_threads(int32 milliseconds_timeout) -> bool;
      static auto run() -> void;
      
      static xtd::usize max_threads_;
      static xtd::usize max_asynchronous_io_threads_;
      static xtd::usize min_threads_;
      static xtd::usize min_asynchronous_io_threads_;
      static static_data static_data_;
    };
  }
}

/// @cond
// Add xtd::delegate::begin_invoke and xtd::delegate::end_invoke methods.
#define __XTD_CORE_INTERNAL__
#include "../internal/__delegate.hpp"
#undef __XTD_CORE_INTERNAL__
/// @endcond

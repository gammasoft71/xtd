/// @file
/// @brief Contains xtd::threading::thread_pool class.
/// @copyright Copyright (c) 2026 Gammasoft. All rights reserved.
#pragma once
#include "registered_wait_handle.hpp"
#include "thread.hpp"
#include "wait_callback.hpp"
#include "wait_or_timer_callback.hpp"
#include "../core_export.hpp"
#include "../static.hpp"
#include "../time_span.hpp"
#include "../types.hpp"

/// @brief Contains the fundamental classes used to access hardware, operating-system services, and more.
namespace xtd {
  /// @brief Provides classes and interfaces for multithreaded programming. In addition to synchronization types such as xtd::threading::mutex, xtd::threading::monitor, xtd::threading::interlocked, and xtd::threading::auto_reset_event, this namespace contains the xtd::threading::thread_pool class for executing work on pooled threads and the xtd::threading::timer class for executing callbacks on thread-pool threads.
  namespace threading {
    /// @cond
    class registered_wait_handle;
    /// @endcond
    
    /// @brief Provides a pool of threads that execute work items, handle registered wait operations, and run callbacks scheduled by timers and other asynchronous operations.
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
    /// If the call to xtd::threading::thread::sleep is removed, the main thread may exit before the queued callback has run. Thread-pool threads are background threads, so they do not keep the application running after all foreground threads have terminated.
    /// @remarks Applications often need threads to wait for events or periodically check for changes. A thread pool can use its worker threads more efficiently by reusing them for queued work. Operations that use thread-pool threads include:
    /// * By default, xtd::threading::task::task and xtd::threading::task::task<result_t> schedule their work on a thread-pool thread.
    /// * Asynchronous timers use the thread pool. Thread pool threads execute callbacks from the xtd::threading::timer class and raise events from the xtd::timers::timer class.
    /// * When you use registered wait handles, a system thread monitors the status of the wait handles. When a wait operation completes, a worker thread from the thread pool executes the corresponding callback function.
    /// * When you call xtd::threading::thread_pool::queue_user_work_item, the supplied xtd::threading::wait_callback is invoked by a worker thread. The optional state object is passed to the callback and can contain the data required by the work item.
    /// @note The threads in the managed thread pool are background threads. That is, their xtd::threading::thread::is_background properties are `true`. This means that a xtd::threading::thread_pool thread will not keep an application running after all foreground threads have exited.
    /// @remarks You can also queue work items that are not related to a wait operation to the thread pool. To request that a work item be handled by a thread in the thread pool, call the xtd::threading::thread_pool::queue_user_work_item method. This method takes as a parameter a reference to the method or delegate that will be called by the thread selected from the thread pool. There is no way to cancel a work item after it has been queued.
    /// @remarks Timer-queue timers and registered wait operations also use the thread pool. Their callback functions are queued to the thread pool.
    /// @remarks There is one thread pool per process. The maximum number of worker threads and asynchronous-operation threads can be retrieved with xtd::threading::thread_pool::get_max_threads and changed with xtd::threading::thread_pool::set_max_threads. Each worker uses the default thread stack size and priority.
    /// @remarks The thread pool creates worker threads on demand, up to the configured maximum for each category. It may also retire idle threads to adapt to the current workload. The aim is to maintain throughput while avoiding unnecessary resource contention.
    /// @note The configured minimum is a target for the number of idle threads maintained by the pool; the number of threads currently executing work can vary as work is queued and completed.
    /// @remarks Use xtd::threading::thread_pool::get_min_threads to retrieve the configured minimum values.
    /// @warning You can use the xtd::threading::thread_pool::set_min_threads method to increase the minimum number of threads. However, unnecessarily increasing these values can cause performance problems. If too many tasks start at the same time, all of them might appear to be slow. In most cases the thread pool will perform better with its own algorithm for allocating threads.
    class core_export_ thread_pool : public xtd::static_object {
    public:
      /// @name Public Static Methods
      
      /// @{
      /// @brief Stops the thread pool and releases its resources.
      /// @remarks This method waits for running worker threads to finish. It does not wait for worker threads that have not been started.
      /// @remarks Use this method when the application is shutting down and the thread pool is no longer needed.
      /// @remarks The xtd::threading::thread::join_all overloads also shut down the thread pool.
      static auto close() -> void;
      
      /// @brief Retrieves the number of additional threads that can be created before the configured maximum is reached.
      /// @return A pair containing the available worker-thread count and asynchronous-operation thread count, respectively.
      /// @remarks The first value is the number of additional worker threads that can be started; the second is the number of additional asynchronous-operation threads that can be started.
      [[nodiscard]] static auto get_available_threads() noexcept -> std::tuple<xtd::usize, xtd::usize>;
      /// @brief Retrieves the number of additional threads that can be created before the configured maximum is reached.
      /// @param worker_threads Receives the number of additional worker threads that can be started.
      /// @param completion_port_threads Receives the number of additional asynchronous-operation threads that can be started.
      /// @remarks The first value is the number of additional worker threads that can be started; the second is the number of additional asynchronous-operation threads that can be started.
      static auto get_available_threads(xtd::usize& worker_threads, xtd::usize& completion_port_threads) noexcept -> void;
      
      /// @brief Retrieves the maximum number of worker threads and asynchronous-operation threads that the thread pool can create.
      /// @return A pair containing the maximum worker-thread count and asynchronous-operation thread count, respectively.
      /// @remarks The first value is the maximum number of worker threads; the second is the maximum number of asynchronous-operation threads.
      /// @remarks You can use the xtd::threading::thread_pool::get_available_threads method to determine the actual number of threads in the thread pool at any given time.
      /// @remarks Use xtd::threading::thread_pool::set_max_threads to change these limits.
      [[nodiscard]] static auto get_max_threads() noexcept -> std::tuple<xtd::usize, xtd::usize>;
      /// @brief Retrieves the maximum number of worker threads and asynchronous-operation threads that the thread pool can create.
      /// @param worker_threads The maximum number of worker threads.
      /// @param completion_port_threads The maximum number of asynchronous-operation threads.
      /// @remarks The first value is the maximum number of worker threads; the second is the maximum number of asynchronous-operation threads.
      /// @remarks You can use the xtd::threading::thread_pool::get_available_threads method to determine the actual number of threads in the thread pool at any given time.
      /// @remarks Use xtd::threading::thread_pool::set_max_threads to change these limits.
      static auto get_max_threads(xtd::usize& worker_threads, xtd::usize& completion_port_threads) noexcept -> void;
      
      /// @brief Retrieves the minimum number of worker threads and asynchronous-operation threads maintained by the thread pool.
      /// @return A pair containing the minimum worker-thread count and asynchronous-operation thread count, respectively.
      [[nodiscard]] static auto get_min_threads() noexcept -> std::tuple<xtd::usize, xtd::usize>;
      /// @brief Retrieves the minimum number of worker threads and asynchronous-operation threads maintained by the thread pool.
      /// @param worker_threads Receives the minimum number of worker threads.
      /// @param completion_port_threads Receives the minimum number of asynchronous-operation threads.
      static auto get_min_threads(xtd::usize& worker_threads, xtd::usize& completion_port_threads) noexcept -> void;
      
      /// @brief Waits for the thread pool's worker threads to finish.
      /// @remarks This method waits for running worker threads to finish. It does not wait for worker threads that have not been started.
      /// @remarks Use this method when the application is shutting down and the thread pool is no longer needed.
      /// @remarks The xtd::threading::thread::join_all overloads also shut down the thread pool.
      static auto join_all() -> void;
      /// @brief Waits for the thread pool's worker threads to finish.
      /// @param milliseconds_timeout The maximum time to wait for the worker threads to terminate, in milliseconds.
      /// @return `true` if all worker threads have terminated; otherwise, `false` if the timeout expires first.
      /// @remarks Threads that are not joinable are skipped.
      /// @remarks Use this method when the application is shutting down and the thread pool is no longer needed.
      static auto join_all(xtd::int32 milliseconds_timeout) -> bool;
      /// @brief Waits for the thread pool's worker threads to finish.
      /// @param timeout The maximum time to wait for the worker threads to terminate.
      /// @return `true` if all worker threads have terminated; otherwise, `false` if the timeout expires first.
      /// @remarks Threads that are not joinable are skipped.
      /// @remarks Use this method when the application is shutting down and the thread pool is no longer needed.
      static auto join_all(const xtd::time_span& timeout) -> bool;
      
      /// @brief Queues a callback for execution by a thread-pool worker.
      /// @param callback The callback to execute.
      static auto queue_user_work_item(const xtd::threading::wait_callback& callback) -> void;
      /// @brief Queues a callback for execution by a thread-pool worker.
      /// @param callback The callback to execute.
      /// @param state The object passed to the callback.
      static auto queue_user_work_item(const xtd::threading::wait_callback& callback, const xtd::any_object& state) -> void;
      
      /// @brief Registers a callback to be invoked when a wait handle is signaled or its timeout expires.
      /// @param wait_object The wait handle to monitor. Mutex handles are not supported.
      /// @param callback The callback to invoke when the wait operation completes.
      /// @param state The object to pass to the callback.
      /// @param milliseconds_timeout_interval The timeout in milliseconds. A value of `0` checks the handle state without waiting; `-1` waits indefinitely.
      /// @param execute_only_once `true` to unregister the wait after the first callback; `false` to continue waiting and invoke the callback each time the wait operation completes, until it is unregistered.
      /// @return A registered_wait_handle that represents the registered wait operation.
      /// @exception xtd::argument_out_of_range_exception The timeout is negative and is not infinite.
      static auto register_wait_for_single_object(xtd::threading::wait_handle& wait_object, const xtd::threading::wait_or_timer_callback& callback, const xtd::any_object& state, xtd::int32 milliseconds_timeout_interval, bool execute_only_once) -> xtd::threading::registered_wait_handle;
      /// @brief Registers a callback to be invoked when a wait handle is signaled or its timeout expires.
      /// @param wait_object The wait handle to monitor. Mutex handles are not supported.
      /// @param callback The callback to invoke when the wait operation completes.
      /// @param state The object to pass to the callback.
      /// @param milliseconds_timeout_interval The timeout in milliseconds. A value of `0` checks the handle state without waiting; `-1` waits indefinitely.
      /// @param execute_only_once `true` to unregister the wait after the first callback; `false` to continue waiting and invoke the callback each time the wait operation completes, until it is unregistered.
      /// @return A registered_wait_handle that represents the registered wait operation.
      /// @exception xtd::argument_out_of_range_exception The timeout is negative and is not infinite.
      static auto register_wait_for_single_object(xtd::threading::wait_handle& wait_object, const xtd::threading::wait_or_timer_callback& callback, const xtd::any_object& state, xtd::int64 milliseconds_timeout_interval, bool execute_only_once) -> xtd::threading::registered_wait_handle;
      /// @brief Registers a callback to be invoked when a wait handle is signaled or its timeout expires.
      /// @param wait_object The wait handle to monitor. Mutex handles are not supported.
      /// @param callback The callback to invoke when the wait operation completes.
      /// @param state The object to pass to the callback.
      /// @param timeout The timeout. A value of `time_span::zero()` checks the handle state without waiting; an infinite timeout waits indefinitely.
      /// @param execute_only_once `true` to unregister the wait after the first callback; `false` to continue waiting and invoke the callback each time the wait operation completes, until it is unregistered.
      /// @return A registered_wait_handle that represents the registered wait operation.
      /// @exception xtd::argument_out_of_range_exception The timeout is negative and is not infinite.
      static auto register_wait_for_single_object(xtd::threading::wait_handle& wait_object, const xtd::threading::wait_or_timer_callback& callback, const xtd::any_object& state, const xtd::time_span& timeout, bool execute_only_once) -> xtd::threading::registered_wait_handle;
      /// @brief Registers a callback to be invoked when a wait handle is signaled or its timeout expires.
      /// @param wait_object The wait handle to monitor. Mutex handles are not supported.
      /// @param callback The callback to invoke when the wait operation completes.
      /// @param state The object to pass to the callback.
      /// @param milliseconds_timeout_interval The timeout in milliseconds. A value of `0` checks the handle state without waiting; `-1` waits indefinitely.
      /// @param execute_only_once `true` to unregister the wait after the first callback; `false` to continue waiting and invoke the callback each time the wait operation completes, until it is unregistered.
      /// @return A registered_wait_handle that represents the registered wait operation.
      /// @exception xtd::argument_out_of_range_exception The timeout is negative and is not infinite.
      static auto register_wait_for_single_object(xtd::threading::wait_handle& wait_object, const xtd::threading::wait_or_timer_callback& callback, const xtd::any_object& state, xtd::uint32 milliseconds_timeout_interval, bool execute_only_once) -> xtd::threading::registered_wait_handle;
      
      /// @brief Sets the maximum number of worker threads and asynchronous-operation threads.
      /// @param worker_threads The maximum number of worker threads.
      /// @param completion_port_threads The maximum number of asynchronous-operation threads.
      /// @return `true` if the change is successful; otherwise, `false`.
      static auto set_max_threads(xtd::usize worker_threads, xtd::usize completion_port_threads) -> bool;
      
      /// @brief Sets the minimum number of worker threads and asynchronous-operation threads that the thread pool aims to maintain.
      /// @param worker_threads The minimum number of worker threads.
      /// @param completion_port_threads The minimum number of asynchronous-operation threads.
      /// @return `true` if the change is successful; otherwise, `false`.
      static auto set_min_threads(xtd::usize worker_threads, xtd::usize completion_port_threads) -> bool;
      /// @}
      
    private:
      friend class registered_wait_handle;
      struct async_worker_item;
      struct user_worker_item;
      struct async_worker_thread;
      struct user_worker_thread;
      template<typename worker_thread_t>
      class workers;
      struct gate;
    };
  }
}

/// @cond
// Add xtd::delegate::begin_invoke and xtd::delegate::end_invoke methods.
#define __XTD_CORE_INTERNAL__
#include "../internal/__delegate.hpp"
#undef __XTD_CORE_INTERNAL__
/// @endcond

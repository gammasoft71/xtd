/// @file
/// @brief Contains xtd::forms::application class.
/// @copyright Copyright (c) 2026 Gammasoft. All rights reserved.
#pragma once
#include "../forms_export.hpp"
#include "../forms_namespace_aliases.hpp"
#include "../threading/thread_exception_event_handler.hpp"
#include "style_sheets/style_sheet.hpp"
#include "application_appearance.hpp"
#include "application_context.hpp"
#include "control_appearance.hpp"
#include "form_collection.hpp"
#include "imessage_filter.hpp"
#include "message.hpp"
#include "message_loop_callback.hpp"
#include <xtd/delegate>
#include <xtd/event_handler>
#include <xtd/static>
#include <cstdint>
#include <memory>
#include <vector>

/// @brief The xtd namespace contains all fundamental classes to access Hardware, Os, System, and more.
namespace xtd {
  /// @brief The xtd::forms namespace contains classes for creating Windows-based applications that take full advantage of the rich user interface features available in the Microsoft Windows operating system, Apple macOS and Linux like Ubuntu operating system.
  namespace forms {
    /// @cond
    class input_dialog;
    class message_box;
    /// @endcond
    
    /// @brief Provides static methods and properties to manage an application, such as methods to start and stop an application, to process Windows messages, and methods to get information about an application. This class cannot be inherited.
    /// @par Header
    /// ```cpp
    /// #include <xtd/forms/application>
    /// ```
    /// @par Namespace
    /// xtd::forms
    /// @par Library
    /// xtd.forms
    /// @ingroup xtd_forms application
    /// @remarks The application class has methods to start and stop applications and threads, and to process Windows messages, as follows:
    /// * run() starts an application message loop on the current thread and, optionally, makes a form visible.
    /// * exit() or exit_thread() stops a message loop.
    /// * do_events() processes messages while your program is in a loop.
    /// * add_message_filter() adds a message filter to the application message pump to monitor Windows messages.
    /// @remarks You cannot create an instance of this class.
    /// @par Examples
    /// The following code example demonstrates the use of application class.
    /// @include application.cpp
    /// @par Examples
    ///  How to manage exception with application class.
    /// @include application_and_exception.cpp
    class forms_export_ application final static_ {
    public:
      /// @name Public Static Properties
      
      /// @{
      /// @brief Gets a value indicating whether the caller can quit this application.
      /// @return `true` if the caller can quit this application; otherwise, `false`.
      /// @remarks This method returns `false` if it is called from a control being hosted within a Web browser. Thus, the control cannot quit the application.
      [[nodiscard]] static auto allow_quit() noexcept -> bool;
      
      /// @brief Sets application appearance.
      /// @param value One of xtd::forms::application_appearance values. THe default is xtd::forms::application_appearance::system.
      /// @remarks The application appearance determine how the application is shown:
      /// * xtd::control::application_appearance::system : The appearance of the application is determined by the user's operating system.
      /// * xtd::control::application_appearance::light : The appearance of the application is forced to light.
      /// * xtd::control::application_appearance::dark : The appearance of the application is forced to dark.
      static auto application_appearance(xtd::forms::application_appearance value) -> void;
      /// @brief Gets application appearance.
      /// @return One of xtd::forms::application_appearance values. THe default is xtd::forms::application_appearance::system.
      /// @remarks The application appearance determine how the application is shown:
      /// * xtd::control::application_appearance::system : The appearance of the application is determined by the user's operating system.
      /// * xtd::control::application_appearance::light : The appearance of the application is forced to light.
      /// * xtd::control::application_appearance::dark : The appearance of the application is forced to dark.
      [[nodiscard]] static auto application_appearance() noexcept -> xtd::forms::application_appearance;

      /// @brief Gets the application context associate to the application.
      /// @return An application context.
      /// @remarks The application context can be created by the user and sent to the application when the xtd::forms::application::run method is called.
      [[nodiscard]] static auto application_context() noexcept -> xtd::forms::application_context&;
      
      /// @brief Gets button images are enabled.
      /// @return `true` if button images aree enabled; otherwise `false`.
      /// @remarks The default value is `true`.
      /// @remarks This method has an effect only on linux.
      [[nodiscard]] static auto button_images() noexcept -> bool;
      /// @brief Gets button images are enabled.
      /// @param value `true` if button images aree enabled; otherwise `false`.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks The default value is `true`.
      /// @remarks This method has an effect only on linux.
      static auto button_images(bool value) -> void;
      
      /// @brief Gets the path for the application data that is shared among all users.
      /// @return The path for the application data that is shared among all users.
      /// @remarks If a path does not exist, one is created in the following format: base_path\company_name\product_name\product_version
      /// @remarks product_version first looks to see if the assembly containing the main executable has the AssemblyInformationalVersion attribute on it. If this attribute exists, it is used for both product_version and common_app_data_path. If this attribute does not exist, both properties use the version of the executable file instead.
      /// @remarks The path will be different depending on whether the Windows Forms application is deployed using ClickOnce. ClickOnce applications are stored in a per-user application cache in the C:\Documents and Settings\username directory. For more information, see Accessing Local and Remote Data in ClickOnce Applications.
      [[nodiscard]] static auto common_app_data_path() noexcept -> xtd::string;
      
      /*
       /// @brief Gets the registry key for the application data that is shared among all users.
       /// @return A RegistryKey representing the registry key of the application data that is shared among all users.
       /// @remarks If the key does not exist, it is created in the following format: local_machine\software\company_name\product_name\product_version
       [[nodiscard]] static auto common_app_data_registry() -> microsoft::win32::registry_key;
       */
      
      /// @brief Gets the company name associated with the application.
      /// @return The company name.
      /// @par Examples
      /// The following code example gets this property and displays its value in a text box. The example requires that textBox1 has been placed on a form.
      /// ```cpp
      /// void PrintCompanyName() {
      ///   textBox1.Text(xtd::string::format("The company name is: {0}", application::company_name);
      /// }
      /// ```
      [[nodiscard]] static auto company_name() noexcept -> xtd::string;

      /// @brief Sets control appearance  by default.
      /// @param value One of xtd::forms::control_appearance values. THe default is xtd::forms::control_appearance::standard.
      /// @remarks The control appearance determine how the control is drawed :
      /// * xtd::control::control_appearance::standard : The appearance of the control is determined by current theme of xtd.
      /// * xtd::control::control_appearance::system : The appearance of the control is determined by the user's operating system.
      static auto control_appearance(xtd::forms::control_appearance value) -> void;
      /// @brief Gets control appearance  by default.
      /// @return One of xtd::forms::control_appearance values. THe default is xtd::forms::control_appearance::standard.
      /// @remarks The control appearance determine how the control is drawed :
      /// * xtd::control::control_appearance::standard : The appearance of the control is determined by current theme of xtd.
      /// * xtd::control::control_appearance::system : The appearance of the control is determined by the user's operating system.
      static auto control_appearance() noexcept -> xtd::forms::control_appearance;

      /// @brief Gets the executable name for the executable file that started the application, including the executable extension.
      /// @return The executable name and executable name for the executable file that started the application.<br><br>
      [[nodiscard]] static auto executable_name() noexcept -> xtd::string;
      
      /// @brief Gets the path for the executable file that started the application, including the executable name.
      /// @return The path and executable name for the executable file that started the application.<br><br>
      [[nodiscard]] static auto executable_path() noexcept -> xtd::string;
      
      /// @brief Gets a value indicating whether font size correction is enabled.
      /// @return `true` if font size correction is enabled; otherwise `false`.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks By default, xtd corrects the size of fonts on non-Windows operating systems so that they have the same aspect ratio as Windows.
      /// @remarks If you disable this option, you will use the actual native font size of the operating system.
      /// @remarks This method has an effect only on non Windows operating system.
      [[nodiscard]] static auto font_size_correction() -> bool;
      /// @brief Sets a value indicating whether font size correction is enabled.
      /// @param value `true` if font size correction is enabled; otherwise `false`.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks By default, xtd corrects the size of fonts on non-Windows operating systems so that they have the same aspect ratio as Windows.
      /// @remarks If you disable this option, you will use the actual native font size of the operating system.
      /// @remarks This method has an effect only on non Windows operating system.
      static auto font_size_correction(bool value) -> void;
      
      /// @brief Gets a value indicating whether application appearance is dark.
      /// @return `true` if appearance is dark; otherwise `false`.
      [[nodiscard]] static auto is_dark_appearance() noexcept -> bool;
      
      /// @brief Gets a value indicating whether application appearance is light.
      /// @return `true` if appearance is light; otherwise `false`.
      [[nodiscard]] static auto is_light_appearance() noexcept -> bool;
      
      /// @brief Gets the optional main form owned by the application.
      /// @return The optional main form.
      /// @remarks The return value doesn't necessarily contain the main form, as an application doesn't always have a main form. In fact, the xtd::forms::application method can be called with the xtd::forms::application_context class, which doesn't contain a main form.
      [[nodiscard]] static auto main_form() -> std::optional<form_ref>;
      
      /// @brief Gets menu images are enabled.
      /// @return `true` if menu images aree enabled; otherwise `false`.
      /// @remarks The default value is `true`.
      /// @remarks This method has an effect only on linux.
      [[nodiscard]] static auto menu_images() noexcept -> bool;
      /// @brief Sets menu images ilages are enabled.
      /// @param value `true` if menu images aree enabled; otherwise `false`.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks The default value is `true`.
      /// @remarks This method has an effect only on linux.
      static auto menu_images(bool value) -> void;
      
      /// @brief Gets a value indicating whether a message loop exists on this thread.
      /// @return `true` if a message loop exists; otherwise, `false`.
      [[nodiscard]] static auto message_loop() noexcept -> bool;
      
      /// @brief Gets a collection of open forms owned by the application.
      /// @return A form_collection containing all the currently open forms owned by this application.
      /// @remarks The open_forms property represents a read-only collection of forms owned by the application.
      [[nodiscard]] static auto open_forms() noexcept -> const form_collection;
      
      /// @brief Gets the product name associated with this application.
      /// @return The product name.
      [[nodiscard]] static auto product_name() noexcept -> xtd::string;
      
      /// @brief Gets the product version associated with this application.
      /// @return The product version.
      [[nodiscard]] static auto product_version() noexcept -> xtd::string;
      
      /// @brief Gets the path for the executable file that started the application, not including the executable name.
      /// @return The path for the executable file that started the application.
      [[nodiscard]] static auto startup_path() noexcept -> xtd::string;
      
      /// @brief Gets current xtd::forms::style_sheets::style_sheet style sheet.
      /// @return The current xtd::forms::style_sheets::style_sheet style sheet.
      /// @remarks For more information, see [Style sheets overview](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.forms/Style%20sheets/style_sheets_overview).
      [[nodiscard]] static auto style_sheet() noexcept -> const xtd::forms::style_sheets::style_sheet&;
      /// @brief Sets current xtd::forms::style_sheets::style_sheet style sheet.
      /// @param value The current xtd::forms::style_sheets::style_sheet style sheet.
      /// @remarks For more information, see [Style sheets overview](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.forms/Style%20sheets/style_sheets_overview).
      static auto style_sheet(const xtd::forms::style_sheets::style_sheet& value) -> void;

      /// @brief Gets the installed xtd::forms::style_sheets::style_sheet style sheets.
      /// @return The installed xtd::forms::style_sheets::style_sheet style sheets.
      /// @remarks For more information, see [Style sheets overview](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.forms/Style%20sheets/style_sheets_overview).
      [[nodiscard]] static auto style_sheets() noexcept -> const xtd::forms::style_sheets::style_sheet::style_sheets_t&;
      
      /// @brief Gets the installed xtd::forms::style_sheets::style_sheet style sheet names.
      /// @return The installed xtd::forms::style_sheets::style_sheet names.
      /// @remarks For more information, see [Style sheets overview](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.forms/Style%20sheets/style_sheets_overview).
      [[nodiscard]] static auto style_sheet_names() noexcept -> const xtd::forms::style_sheets::style_sheet::style_sheet_names_t&;
      
      /// @brief Gets a value indicating whether the system font size is enabled.
      /// @return `true` if the system font size is enabled; otherwise `false`.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks By default, xtd automatically limits the system font size to 9 points if it is larger than 9.
      /// @remarks If you enable this option, you can use the actual font size of the system if it exceeds 9 points and at the same time the default sizes of the different controls will be adapted as well.
      /// @remarks This method has an effect only on Gtk.
      [[nodiscard]] static auto system_font_size() noexcept -> bool;
      /// @brief Sets a value indicating whether the system font size is enabled.
      /// @param value `true` if the system font size is enabled; otherwise `false`.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks By default, xtd automatically limits the system font size to 9 points if it is larger than 9.
      /// @remarks If you enable this option, you can use the actual font size of the system if it exceeds 9 points and at the same time the default sizes of the different controls will be adapted as well.
      /// @remarks This method has an effect only on Gtk.
      static auto system_font_size(bool value) -> void;
      
      /// @brief Gets system xtd::forms::style_sheets::style_sheet style sheet.
      /// @return The system xtd::forms::style_sheets::style_sheet style sheet.
      /// @remarks The system style sheet is the style sheet corresponding to the current Operating System and the current Desktop Environment.
      /// @remarks For more information, see [Style sheets overview](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.forms/Style%20sheets/style_sheets_overview).
      [[nodiscard]] static auto system_style_sheet() noexcept -> const xtd::forms::style_sheets::style_sheet&;
      
      /// @brief Gets the path for the application data of a user.
      /// @return The path for the application data of a user.
      /// @remarks If a path does not exist, one is created in the following format: base_path\company_name\product_name\product_version
      /// @remarks Data stored in this path is part of user profile that is enabled for roaming. A roaming user works on more than one computer in a network. The user profile for a roaming user is kept on a server on the network and is loaded onto a system when the user logs on. For a user profile to be considered for roaming, the operating system must support roaming profiles and it must be enabled.
      /// @remarks A typical base path is "C:\Documents and Settings\username\Application Data".
      [[nodiscard]] static auto user_app_data_path() noexcept -> xtd::string;
      
      /*
       /// @brief Gets the registry key for the application data of a user.
       /// @return A registry_key representing the registry key for the application data specific to the user.
       /// @remarks If the key does not exist, it is created in the following format: current_user\software\company_name\product_name\product_version
       /// @remarks Data stored in this key is part of user profile that is enabled for roaming. A roaming user works on more than one computer in a network. The user profile for a roaming user is kept on a server on the network and is loaded onto a system when the user logs on. For a user profile to be considered for roaming, the operating system must support roaming profiles and it must be enabled.
       [[nodiscard]] static auto user_app_data_registry() -> microsoft::win32::registry_key;
       */
      
      /// @brief Gets whether the wait cursor is used for all open forms of the application.
      /// @return `true` is the wait cursor is used for all open forms; otherwise, `false`.
      /// @remarks When this property is set to `true`, the use_wait_cursor property of all open forms in the application will be set to `true`. This call will not return until this property has been set on all forms. Use this property when you have a long-running operation, and want to indicate in all application forms that the operation is still processing.
      /// @par Examples
      /// The following code example demonstrates the use of application use wait cursor property.
      /// @include application_use_wait_cursor.cpp
      [[nodiscard]] static auto use_wait_cursor() noexcept -> bool;
      /// @brief Sets whether the wait cursor is used for all open forms of the application.
      /// @param use_wait_cursor `true` is the wait cursor is used for all open forms; otherwise, `false`.
      /// @remarks When this property is set to `true`, the use_wait_cursor property of all open forms in the application will be set to `true`. This call will not return until this property has been set on all forms. Use this property when you have a long-running operation, and want to indicate in all application forms that the operation is still processing.
      /// @par Examples
      /// The following code example demonstrates the use of application use wait cursor property.
      /// @include application_use_wait_cursor.cpp
      static auto use_wait_cursor(bool use_wait_cursor) -> void;
      
      /// @brief Gets a value that indicates whether visual styles are enabled for the application.
      /// @return `true` if visual styles are enabled; otherwise, `false`.
      /// @remarks This method enables visual styles for the application. Visual styles are the colors, fonts, and other visual elements that form an operating system theme. Controls will draw with visual styles if the control and the operating system support it. To have an effect, enable_visual_styles() must be called before creating any controls in the application; typically, enable_visual_styles() is the first line in the Main function. A separate manifest is not required to enable visual styles when calling enable_visual_styles().
      /// @remarks This method has an effect only on Windows.
      [[nodiscard]] static auto visual_styles() noexcept -> bool;
      /// @brief Sets a value that indicates whether visual styles are enabled for the application.
      /// @param value `true` if visual styles are enabled; otherwise, `false`.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks This method enables visual styles for the application. Visual styles are the colors, fonts, and other visual elements that form an operating system theme. Controls will draw with visual styles if the control and the operating system support it. To have an effect, enable_visual_styles() must be called before creating any controls in the application; typically, enable_visual_styles() is the first line in the Main function. A separate manifest is not required to enable visual styles when calling enable_visual_styles().
      /// @remarks This method has an effect only on Windows.
      static auto visual_styles(bool value) -> void;
      /// @}
      
      /// @name Public Static Events
      
      /// @{
      /// @brief Occurs when the application is about to shut down.
      /// @remarks You must attach the event handlers to the application_exit event to perform unhandled, required tasks before the application stops running. You can close files opened by this application, or dispose of objects that garbage collection did not reclaim.
      /// @remarks For more information about handling events, see [Handling and Raising Events](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.core/Events/overview).
      static event<application, event_handler> application_exit;
      
      /// @brief Occurs when the application is about to enter a modal state.
      /// @remarks For more information about handling events, see [Handling and Raising Events](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.core/Events/overview).
      static event<application, event_handler> enter_thread_modal;
      
      /// @brief Occurs when the application finishes processing and is about to enter the idle state.
      /// @remarks If you have tasks that you must perform before the thread becomes idle, attach them to this event.
      /// @remarks For more information about handling events, see [Handling and Raising Events](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.core/Events/overview).
      /// @par Examples
      /// The following code example demonstrates the use of application idle event.
      /// @include application_idle.cpp
      static event<application, event_handler> idle;
      
      /// @brief Occurs when the application is about to leave a modal state.
      /// @remarks For more information about handling events, see [Handling and Raising Events](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.core/Events/overview).
      static event<application, event_handler> leave_thread_modal;
      
      /// @brief Occurs when an untrapped thread exception is thrown.
      /// @remarks This event allows your Windows Forms application to handle otherwise unhandled exceptions that occur in Windows Forms threads. Attach your event handlers to the thread_exception event to deal with these exceptions, which will leave your application in an unknown state. Where possible, exceptions should be handled by a structured exception handling block.
      /// @remarks You can change whether this callback is used for unhandled Windows Forms thread exceptions by setting set_unhandled_exception_mode. To catch exceptions that occur in threads not created and owned by Windows Forms, use the unhandled_exception event handler.
      /// @note To guarantee that no activations of this event are missed, you must attach a handler before you call application::run.
      /// @remarks For more information about handling events, see [Handling and Raising Events](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.core/Events/overview).
      /// @par Examples
      /// The following example demonstrates how to use xtd::application::thread_exception event.
      /// @include application_thread_exception.cpp
      static event<application, threading::thread_exception_event_handler> thread_exception;
      
      /// @brief Occurs when a thread is about to shut down. When the main thread for an application is about to be shut down, this event is raised first, followed by an application_exit event.
      /// @remarks You must attach the event handlers to the thread_exit event to perform any unhandled, required tasks before the thread stops running. Close files opened by this thread, or dispose of objects that the garbage collector did not reclaim.
      /// @remarks For more information about handling events, see [Handling and Raising Events](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.core/Events/overview).
      static event<application, event_handler> thread_exit;
      /// @}
      
      /// @name Public Static Methods
      
      /// @{
      /// @brief Adds a message filter to monitor Windows messages as they are routed to their destinations.
      /// @param The implementation of the imessage_filter interface you want to install.
      /// @remarks Use a message filter to prevent specific events from being raised or to perform special operations for an event before it is passed to an event handler. Message filters are unique to a specific thread.
      static auto add_message_filter(const imessage_filter& value) -> void;
      
      /// @brief Processes all Windows messages currently in the message queue.
      /// @remarks When you run a Windows form, it creates the new form, which then waits for events to handle. Each time the form handles an event, it processes all the code associated with that event. All other events wait in the queue. While your code handles the event, your application does not respond. For example, the window does not repaint if another window is dragged on top.
      /// @remarks If you call do_events in your code, your application can handle the other events. For example, if you have a form that adds data to a list_box and add do_events to your code, your form repaints when another window is dragged over it. If you remove do_events from your code, your form will not repaint until the click event handler of the button is finished executing.
      /// @remarks Typically, you use this method in a loop to process messages.
      /// @warning Calling this method causes the current thread to be suspended while all waiting window messages are processed. If a message causes an event to be triggered, then other areas of your application code may execute. This can cause your application to exhibit unexpected behaviors that are difficult to debug. If you perform operations or computations that take a long time, it is often preferable to perform those operations on a new thread.
      static auto do_events() -> void;
      
      /// @brief Enables visual styles for the application.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks This method enables visual styles for the application. Visual styles are the colors, fonts, and other visual elements that form an operating system theme. Controls will draw with visual styles if the control and the operating system support it. To have an effect, enable_visual_styles() must be called before creating any controls in the application; typically, enable_visual_styles() is the first line in the Main function. A separate manifest is not required to enable visual styles when calling enable_visual_styles().
      /// @remarks This method has an effect only on Windows.
      static auto enable_visual_styles() -> void;
      
      /// @brief Informs all message pumps that they must terminate, and then closes all application windows after the messages have been processed.
      /// @remarks The exit method stops all running message loops on all threads and closes all windows of the application. This method does not necessarily force the application to exit. The exit method is typically called from within a message loop, and forces Run to return. To exit a message loop for the current thread only, call exit_thread.
      /// @remarks Exit raises the following events and performs the associated conditional actions:
      /// * A form_closing event is raised for every form represented by the open_forms property. This event can be canceled by setting the cancel property of their form_closing_event_args parameter to `true`.
      /// * If one of more of the handlers cancels the event, then exit returns without further action. Otherwise, a form_closed event is raised for every open form, then all running message loops and forms are closed.
      static auto exit() -> void;
      
      /// @brief Informs all message pumps that they must terminate, and then closes all application windows after the messages have been processed.
      /// @param e Returns whether any Form within the application cancelled the exit.
      /// @remarks The exit method stops all running message loops on all threads and closes all windows of the application. This method does not necessarily force the application to exit. The exit method is typically called from within a message loop, and forces Run to return. To exit a message loop for the current thread only, call exit_thread.
      /// @remarks Exit raises the following events and performs the associated conditional actions:
      /// * A form_closing event is raised for every form represented by the open_forms property. This event can be canceled by setting the cancel property of their form_closing_event_args parameter to `true`.
      /// * If one of more of the handlers cancels the event, then exit returns without further action. Otherwise, a form_closed event is raised for every open form, then all running message loops and forms are closed.
      static auto exit(cancel_event_args& e) -> void;
      
      /// @brief Exits the message loop on the current thread and closes all windows on the thread.
      /// @remarks Use this method to exit the message loop of the current thread. This method causes the call to run for the current thread to return. To exit the entire application, call exit.
      static auto exit_thread() -> void;
      
      /// @brief Gets the installed xtd::forms::style_sheets::style_sheet style sheet from specified name.
      /// @return The xtd::forms::style_sheets::style_sheet style sheet from name.
      /// @exception xtd::argument_exception The style sheet name not tvalid.
      /// @remarks Use xtd::forms::style_sheets::style_sheet::style_sheet_names to retreive valid style sheet names.
      /// @remarks For more information, see [Style sheets overview](https://gammasoft71.github.io/xtd/docs/documentation/guides/xtd.forms/Style%20sheets/style_sheets_overview).
      [[nodiscard]] static auto get_style_sheet_from_name(const xtd::string& name) -> xtd::forms::style_sheets::style_sheet;
      
      /// @brief Raises the Idle event
      /// @param e The event_args objects to pass to the idle event.
      static auto raise_idle(const event_args& e) -> void;
      
      /// @brief Registers a callback for checking whether the message loop is running in hosted environments.
      /// @param callback The method to call when Windows Forms needs to check if the hosting environment is still sending messages.
      /// @remarks This method is used when hosting Windows Forms in another environment. In hosted environments, the message_loop property will always return `false` if Windows Forms is not processing messages. Use this callback to tell Windows Forms if the hosting environment is still processing messages.
      static auto register_message_loop_callback(message_loop_callback callback) -> void;
      
      /// @brief Removes a message filter from the message pump of the application.
      /// @param value The implementation of the imessage_filter to remove from the application.
      /// @remarks You can remove a message filter when you no longer want to capture Windows messages before they are dispatched.
      static auto remove_message_filter(const imessage_filter& value) -> void;
      
      /// @brief Shuts down the application and starts a new instance immediately.
      /// @remarks Applications are restarted in the context in which they were initially run.
      /// @remarks If your application was originally supplied command-line options when it first executed, restart will launch the application again with the same options.
      /// @par Examples
      /// The following code example demonstrates the use of application restart method.
      /// @include application_restart.cpp
      static auto restart() -> void;
      
      /// @brief Begins running a standard application message loop on the current thread, without a form.
      /// @remarks In a Win32-based or Windows Forms application, a message loop is a routine in code that processes user events, such as mouse clicks and keyboard strokes. Every running Windows-based application requires an active message loop, called the main message loop. When the main message loop is closed, the application exits. In Windows Forms, this loop is closed when the exit method is called, or when the exit_thread method is called on the thread that is running the main message loop.
      /// @remarks Most Windows Forms developers will not need to use this version of the method. You should use the run(const form&) overload to start an application with a main form, so that the application terminates when the main form is closed. For all other situations, use the run(application_context&) overload, which supports supplying an application_context object for better control over the lifetime of the application.
      /// @par Examples
      /// The following code example demonstrates the use of application run method.
      /// @include application_run.cpp
      static auto run() -> void;
      
      /// @brief Begins running a standard application message loop on the current thread, with an application_context.
      /// @param context An ApplicationContext in which the application is run.
      /// @remarks The message loop runs until xtd::forms::application::exit or xtd::forms::application::exit_thread is called or the xtd::forms::application_context::thread_exit event is raised on the context object.
      /// @par Examples
      /// The following code example demonstrates the use of application run method.
      /// @include application_context.cpp
      static auto run(xtd::forms::application_context& context) -> void;
      
      /// @brief Begins running a standard application message loop on the current thread, and makes the specified form visible.
      /// @param main_form A form that represents the form to make visible.
      /// @remarks Typically, the main function of an application calls this method and passes to it the main window of the application.
      /// @remarks This method adds an event handler to the main_form parameter for the closed event. The event handler calls xtd::forms::application::exit_thread to clean up the application.
      /// @par Examples
      /// The following code example demonstrates the use of application run method.
      /// @include application.cpp
      static auto run(const form& main_form) -> void;
      
      /*
      /// @brief Instructs the application how to respond to unhandled exceptions.
      /// @param mode An unhandled_exception_mode value describing how the application should behave if an exception is thrown without being caught.
      /// @remarks It is often not feasible to catch all of the exceptions thrown by Windows Forms. Using this method, you can instruct your application whether it should catch all unhandled exceptions thrown by Windows Forms components and continue operating, or whether it should expose them to the user and halt execution.
      /// @remarks Call set_unhandled_exception_mode before you instantiate the main form of your application using the run method.
      /// @remarks To catch exceptions that occur in threads not created and owned by Windows Forms, use the unhandled_exception event handler.
      static auto set_unhandled_exception_mode (unhandled_exception_mode mode) -> void;
       */
      
      /*
      /// @brief Instructs the application how to respond to unhandled exceptions, optionally applying thread-specific behavior.
      /// @param mode An unhandled_exception_mode value describing how the application should behave if an exception is thrown without being caught.
      /// @param thread_scope `true` to set the thread exception mode; otherwise, `false`.
      /// @remarks It is often not feasible to catch all of the exceptions thrown by Windows Forms. Using this method, you can instruct your application whether it should catch all unhandled exceptions thrown by Windows Forms components and continue operating, or whether it should expose them to the user and halt execution.
      /// @remarks Call set_unhandled_exception_mode before you instantiate the main form of your application using the run method.
      /// @remarks When threadScope is `true`, the thread exception mode is set. The thread exception mode overrides the application exception mode if mode is not set to automatic.
      /// @remarks When threadScope is `false`, the application exception mode is set. The application exception mode is used for all threads that have the automatic mode. Setting the application exception mode does not affect the setting of the current thread.
      /// @remarks To catch exceptions that occur in threads not created and owned by Windows Forms, use the unhandled_exception event handler.
      static auto set_unhandled_exception_mode (unhandled_exception_mode mode, bool thread_scope);
       */
      /// @}
      
      /// @cond
      [[nodiscard]] static auto __opaque_crt_prv_msg__(intptr, int32, intptr, intptr, intptr, intptr) noexcept;
      /// @endcond
      
      /// @name Public Deprecated Static Properties
      
      /// @{
      /// @brief Return `true` if dark mode is enabled for the application; otherwise return `false`.
      /// @return True is dark mode enabled; otherwise `false`.
      /// @deprecated Replaced by xtd::application::dark_mode - Will be removed in version 1.2.0.
      [[deprecated("Replaced by xtd::application::is_dark_appearance - Will be removed in version 1.2.0.")]]
      [[nodiscard]] static auto dark_mode_enabled() noexcept -> bool;
      
      /// @brief Return `true` if dark mode is enabled for the application; otherwise return `false`.
      /// @return True is light mode enabled; otherwise `false`.
      /// @deprecated Replaced by xtd::application::light_mode - Will be removed in version 1.2.0.
      [[deprecated("Replaced by xtd::application::is_light_appearance - Will be removed in version 1.2.0.")]]
      [[nodiscard]] static auto light_mode_enabled() noexcept -> bool;
      
      /// @brief Gets a value that indicates whether visual styles are enabled for the application.
      /// @return `true` if visual styles are enabled; otherwise, `false`.
      /// @remarks The visual styles can be enabled by calling enable_xtd::forms::application::visual_styles.
      /// @deprecated Replaced by xtd::application::visual_styles - Will be removed in version 1.2.0.
      [[deprecated("Replaced by xtd::application::visual_styles - Will be removed in version 1.2.0.")]]
      [[nodiscard]] static auto use_visual_styles() noexcept -> bool;
      /// @}
      
      /// @name PublicDeprecated Static Methods
      
      /// @{
      /// @brief Enables button images for the application.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks This method has an effect only on linux.
      /// @deprecated Replaced by xtd::application::button_images - Will be removed in version 1.2.0.
      [[deprecated("Replaced by xtd::application::button_images - Will be removed in version 1.2.0.")]]
      static auto enable_button_images() -> void;
      
      /// @brief Enables dark mode for the application.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks By default, the dark mode is enabled automatically if the system is in dark mode.
      /// @remarks xtd::forms::application::enable_dark_mode sets the application in dark mode even if your system is in light mode.
      /// @deprecated Replaced by xtd::application::dark_mode - Will be removed in version 1.2.0.
      [[deprecated("Replaced by xtd::application::application_appearance - Will be removed in version 1.2.0.")]]
      static auto enable_dark_mode() -> void;
      
      /// @brief Enables light mode for the application.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks By default, the light mode is enabled automatically if the system is in light mode.
      /// @remarks xtd::forms::application::enable_light_mode sets the application in light mode even if your system is in dark mode.
      /// @deprecated Replaced by xtd::application::light_mode - Will be removed in version 1.2.0.
      [[deprecated("Replaced by xtd::application::application_appearance - Will be removed in version 1.2.0.")]]
      static auto enable_light_mode() -> void;
      
      /// @brief Enables menu images  for the application.
      /// @exception xtd::invalid_operation_exception If this method is called after xtd::forms::application::run.
      /// @remarks This method has an effect only on linux.
      /// @deprecated Replaced by xtd::application::menu_images - Will be removed in version 1.2.0.
      [[deprecated("Replaced by xtd::application::menu_images - Will be removed in version 1.2.0.")]]
      static auto enable_menu_images() -> void;
      /// @}
      
    private:
      friend class control;
      friend class form;
      friend class input_dialog;
      friend class message_box;
      
      [[nodiscard]] static auto close_open_forms() -> bool;
      static auto on_app_thread_exit(object& sender, const event_args& e) -> void;
      [[nodiscard]] static auto on_app_thread_exception() -> bool;
      [[nodiscard]] static auto on_thread_exception(const threading::thread_exception_event_args& e) -> bool;
      static auto raise_enter_thread_modal(const event_args& e) -> void;
      static auto raise_leave_thread_modal(const event_args& e) -> void;
      [[nodiscard]] static auto wnd_proc_(xtd::intptr hwnd, xtd::uint32 msg, xtd::intptr wparam, xtd::intptr lparam, xtd::intptr handle) -> xtd::intptr;
      static auto wnd_proc(message& message) -> void;
      static auto wm_activate_app(message& message) -> void;
      static auto wm_app_idle(message& message) -> void;
      static auto wm_quit(message& message) -> void;
      
      static inline xtd::forms::application_appearance application_appearance_ = application_appearance::system;
      static bool button_images_;
      static xtd::forms::application_context internal_context_;
      static xtd::forms::application_context* context_;
      static xtd::forms::control_appearance control_appearance_;
      static bool font_size_correction_;
      static bool menu_images_;
      static bool message_loop_;
      static bool raise_idle_;
      static bool system_font_size_;
      static bool use_wait_cursor_;
      static bool visual_styles_;
    };
    
    /// @code
    inline struct ___init_application_appearance___ {
      ___init_application_appearance___() {
#if defined(__XTD_APPLICATION_APPEARANCE__)
        application::application_appearance(__XTD_APPLICATION_APPEARANCE__);
#else
        application::application_appearance(xtd::forms::application_appearance::system);
#endif
      }
    } ___init_application_appearance_value___;
    /// @endcode
  }
}

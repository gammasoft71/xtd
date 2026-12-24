#pragma once
#include <map>
#include <xtd/argument_exception>
#include <xtd/bit_converter>
#include <xtd/action>
#include <xtd/console>
#include <xtd/diagnostics/process>

#include "appkit_gui_project.hpp"
#include "appkit_c_gui_project.hpp"
#include "appkit_cpp_gui_project.hpp"
#include "blank_solution_project.hpp"
#include "c_console_project.hpp"
#include "c_shared_library_project.hpp"
#include "c_static_library_project.hpp"
#include "catch2_unit_test_application_project.hpp"
#include "cpp_console_project.hpp"
#include "cpp_shared_library_project.hpp"
#include "cpp_static_library_project.hpp"
#include "csharp_console_project.hpp"
#include "csharp_shared_library_project.hpp"
#include "fltk_gui_project.hpp"
#include "gtest_unit_test_application_project.hpp"
#include "gtk_gui_project.hpp"
#include "gtk_c_gui_project.hpp"
#include "gtkmm_gui_project.hpp"
#include "qt_gui_project.hpp"
#include "objectivec_console_project.hpp"
#include "objectivec_shared_library_project.hpp"
#include "objectivec_static_library_project.hpp"
#include "objectivecpp_console_project.hpp"
#include "objectivecpp_shared_library_project.hpp"
#include "objectivecpp_static_library_project.hpp"
#include "project_language.hpp"
#include "project_sdk.hpp"
#include "project_type.hpp"
#include "swift_console_project.hpp"
#include "swift_shared_library_project.hpp"
#include "swift_static_library_project.hpp"
#include "swiftui_gui_project.hpp"
#include "win32_gui_project.hpp"
#include "win32_c_gui_project.hpp"
#include "winforms_gui_project.hpp"
#include "wpf_gui_project.hpp"
#include "wxwidgets_gui_project.hpp"
#include "xtd_blank_solution_project.hpp"
#include "xtd_c_blank_solution_project.hpp"
#include "xtd_c_console_project.hpp"
#include "xtd_c_gui_project.hpp"
#include "xtd_c_shared_library_project.hpp"
#include "xtd_c_static_library_project.hpp"
#include "xtd_c_unit_test_application_project.hpp"
#include "xtd_console_project.hpp"
#include "xtd_gui_project.hpp"
#include "xtd_shared_library_project.hpp"
#include "xtd_static_library_project.hpp"
#include "xtd_unit_test_application_project.hpp"

namespace xtdc_command {
  enum class operation_status {
    success,
    error,
    build_error,
    clean_error,
    invalid_language,
    invalid_sdk,
    invalid_sdk_with_current_project,
    already_exist,
    not_exist,
    unknown_project,
  };
  class project_management {
    class change_current_directory {
    public:
      change_current_directory(const xtd::string& current_directory) {
        if (!xtd::io::directory::exists(current_directory)) xtd::io::directory::create_directory(current_directory);
        xtd::environment::current_directory(current_directory);
      }
      ~change_current_directory() {xtd::environment::current_directory(previous_current_directoy_);}
    private:
      xtd::string previous_current_directoy_ = xtd::environment::current_directory();
    };
    
  public:
    explicit project_management(const xtd::string& output) : path_(output.chars().c_str()) {}
    
    static auto get_valid_sdks(project_type type) -> xtd::array<project_sdk> {
      switch (type) {
        case project_type::unknown: return {project_sdk::none};
        case project_type::blank_solution: return {project_sdk::none, project_sdk::xtd/*, project_sdk::xtd_c*/};
        case project_type::console: return {project_sdk::none, project_sdk::xtd/*, project_sdk::xtd_c*/};
        case project_type::gui: return {project_sdk::appkit, project_sdk::appkit_c, project_sdk::appkit_cpp, project_sdk::fltk, project_sdk::gtk, project_sdk::gtk_c, project_sdk::gtkmm, project_sdk::qt, project_sdk::swiftui, project_sdk::win32, project_sdk::win32_c, project_sdk::winforms, project_sdk::wpf, project_sdk::wxwidgets, project_sdk::xtd/*, project_sdk::xtd_c*/};
        case project_type::shared_library: return {project_sdk::none, project_sdk::xtd/*, project_sdk::xtd_c*/};
        case project_type::static_library: return {project_sdk::none, project_sdk::xtd/*, project_sdk::xtd_c*/};
        case project_type::unit_test_application: return {project_sdk::catch2, project_sdk::gtest, project_sdk::xtd/*, project_sdk::xtd_c*/};
      }
      xtd::helpers::throw_helper::throws(xtd::helpers::exception_case::argument, "type is not project_type valid value");
    }
    
    static auto get_valid_languages(project_sdk sdk) -> xtd::array<project_language> {
      switch (sdk) {
        case project_sdk::none: return {project_language::cpp, project_language::c, project_language::csharp, project_language::objectivec, project_language::objectivecpp, project_language::swift};
        case project_sdk::catch2: return {project_language::c, project_language::cpp};
        case project_sdk::appkit: return {project_language::swift};
        case project_sdk::appkit_c: return {project_language::objectivec};
        case project_sdk::appkit_cpp: return {project_language::objectivecpp};
        case project_sdk::fltk: return {project_language::cpp};
        case project_sdk::gtest: return {project_language::c, project_language::cpp};
        case project_sdk::gtk: return {project_language::cpp};
        case project_sdk::gtk_c: return {project_language::c};
        case project_sdk::gtkmm: return {project_language::cpp};
        case project_sdk::qt: return {project_language::cpp};
        case project_sdk::swiftui: return {project_language::swift};
        case project_sdk::win32: return {project_language::cpp};
        case project_sdk::win32_c: return {project_language::c};
        case project_sdk::winforms: return {project_language::csharp};
        case project_sdk::wpf: return {project_language::csharp};
        case project_sdk::wxwidgets: return {project_language::cpp};
        case project_sdk::xtd: return {project_language::cpp};
        //case project_sdk::xtd_c: return {project_language::c};
      }
      xtd::helpers::throw_helper::throws(xtd::helpers::exception_case::argument, "sdk is not project_sdk valid value");
    }
    
    auto add(const xtd::string& name, project_type type, project_sdk sdk, project_language language, bool release) const -> operation_status {
      auto sdks = get_valid_sdks(type);
      if (std::find(sdks.begin(), sdks.end(), sdk) == sdks.end()) return operation_status::invalid_sdk;
      auto languages = get_valid_languages(sdk);
      if (std::find(languages.begin(), languages.end(), language) == languages.end()) return operation_status::invalid_language;
      if (is_path_already_exist_and_not_empty(path_)) return operation_status::already_exist;
      if (!xtd::io::file::exists(xtd::io::path::combine(xtd::io::directory::get_parent(path_).full_name(), "CMakeLists.txt"))) return operation_status::unknown_project;
      auto lines = xtd::collections::generic::list<string> {xtd::io::file::read_all_lines(xtd::io::path::combine(xtd::io::directory::get_parent(path_).full_name(), "CMakeLists.txt"))};
      //if (std::find_if(lines.begin(), lines.end(), [](const xtd::string & value) {return value.contains("find_package(xtd");}) != lines.end() && sdk != project_sdk::xtd) return operation_status::invalid_sdk_with_current_project;
      //if (std::find_if(lines.begin(), lines.end(), [](const xtd::string & value) {return value.contains("find_package(xtd");}) == lines.end() && sdk == project_sdk::xtd) return operation_status::invalid_sdk_with_current_project;
      
      lines.add(xtd::string::format("{}({})", lines.where([](auto&& value) {return value.contains("find_package(xtd");}).count() ? "add_projects" : "add_subdirectory", xtd::io::path::get_file_name(path_)));
      std::map<project_type, xtd::action<const xtd::string&, project_sdk, project_language, bool>> {
        {project_type::blank_solution, {*this, &project_management::create_blank_solution}},
        {project_type::console, {*this, &project_management::create_console}},
        {project_type::gui, {*this, &project_management::create_gui}},
        {project_type::shared_library, {*this, &project_management::create_shared_library}},
        {project_type::static_library, {*this, &project_management::create_static_library}},
        {project_type::unit_test_application, {*this, &project_management::create_unit_test_application}}
      } [type](name, sdk, language, false);
      path_ = xtd::io::directory::get_parent(path_).full_name();
      xtd::io::file::write_all_lines(xtd::io::path::combine(path_, "CMakeLists.txt"), lines.to_array());
      generate_project(name, release);
      return last_exit_code() == EXIT_SUCCESS ? operation_status::success : operation_status::error;
    }

    auto build(const xtd::string& target, bool clean_first, bool release, bool verbose = true) const -> operation_status {
      if (!is_path_already_exist_and_not_empty(path_)) return operation_status::not_exist;
      if (clean_first) clean(release, verbose);
      else generate_project(release, verbose);
      if (last_exit_code() != EXIT_SUCCESS) return operation_status::clean_error;
      change_current_directory current_directory {xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(build_path(), release ? "Release" : "Debug") : build_path()};
      auto output = xtd::string {};
      if (xtd::environment::os_version().is_windows_platform())
        output = launch_process("cmake", xtd::string::format("--build {} --parallel {} --config {}{}{}", build_path(), xtd::environment::processor_count(), (release ? "Release" : "Debug"), xtd::string::is_empty(target) ? "" : xtd::string::format(" --target {}", target), clean_first ? xtd::string::format(" --clean-first {}", target) : ""), false, verbose);
      else if (xtd::environment::os_version().is_macos_platform())
        output = launch_process("cmake", xtd::string::format("--build {} --parallel {} --config {}{}{}", build_path(), xtd::environment::processor_count(), (release ? "Release" : "Debug"), xtd::string::is_empty(target) ? "" : xtd::string::format(" --target {}", target), clean_first ? xtd::string::format(" --clean-first {}", target) : ""), false, verbose);
      else
        output = launch_process("cmake", xtd::string::format("--build {}{}{}", xtd::io::path::combine(build_path(), release ? "Release" : "Debug"), xtd::string::is_empty(target) ? "" : xtd::string::format(" --target {}", target), clean_first ? xtd::string::format(" --clean-first {}", target) : "", xtd::string::format(" -- -j {}", xtd::environment::processor_count())), false, verbose);
      
      if (!verbose && output != ""  && last_exit_code() != EXIT_SUCCESS) xtd::console::write_line(output);
      return last_exit_code() == EXIT_SUCCESS ? operation_status::success : operation_status::error;
    }

    auto clean(bool release, bool verbose = true) const -> operation_status {
      if (!is_path_already_exist_and_not_empty(path_)) return operation_status::not_exist;
      auto build_path = xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(this->build_path(), release ? "Release" : "Debug") : this->build_path();
      if (xtd::io::directory::exists(build_path)) xtd::io::directory::remove(build_path, true);
      generate_project(verbose);
      return last_exit_code() == EXIT_SUCCESS ? operation_status::success : operation_status::error;
    }
    
    auto create(const xtd::string& name, project_type type, project_sdk sdk, project_language language, bool release) const -> operation_status {
      auto sdks = get_valid_sdks(type);
      if (std::find(sdks.begin(), sdks.end(), sdk) == sdks.end()) return operation_status::invalid_sdk;
      auto languages = get_valid_languages(sdk);
      if (std::find(languages.begin(), languages.end(), language) == languages.end()) return operation_status::invalid_language;
      if (is_path_already_exist_and_not_empty(path_)) return operation_status::already_exist;
      xtd::io::directory::create_directory(xtd::io::path::combine(path_, "build"));
      create_doxygen_txt(name);
      create_readme_md(name);
      std::map<project_type, xtd::action<const xtd::string&, project_sdk, project_language, bool>> {
        {project_type::blank_solution, {*this, &project_management::create_blank_solution}},
        {project_type::console, {*this, &project_management::create_console}},
        {project_type::gui, {*this, &project_management::create_gui}},
        {project_type::shared_library, {*this, &project_management::create_shared_library}},
        {project_type::static_library, {*this, &project_management::create_static_library}},
        {project_type::unit_test_application, {*this, &project_management::create_unit_test_application}}
      } [type](name, sdk, language, true);
      generate_project(name, release);
      return last_exit_code() == EXIT_SUCCESS ? operation_status::success : operation_status::error;
    }
    
    auto generate(const xtd::string& name, project_type type, project_sdk sdk, project_language language, bool release) const -> operation_status {
      auto sdks = get_valid_sdks(type);
      if (std::find(sdks.begin(), sdks.end(), sdk) == sdks.end()) return operation_status::invalid_sdk;
      auto languages = get_valid_languages(sdk);
      if (std::find(languages.begin(), languages.end(), language) == languages.end()) return operation_status::invalid_language;
      if (!is_path_already_exist_and_not_empty(path_)) return operation_status::already_exist;
      xtd::io::directory::create_directory(xtd::io::path::combine(path_, "build"));
      create_doxygen_txt(name);
      create_readme_md(name);
      std::map<project_type, xtd::action<const xtd::string&, project_sdk, project_language>> {
        {project_type::blank_solution, {*this, &project_management::generate_blank_solution}},
        {project_type::console, {*this, &project_management::generate_console}},
        {project_type::gui, {*this, &project_management::generate_gui}},
        {project_type::shared_library, {*this, &project_management::generate_shared_library}},
        {project_type::static_library, {*this, &project_management::generate_static_library}},
        {project_type::unit_test_application, {*this, &project_management::generate_unit_test_application}}
      } [type](name, sdk, language);
      generate_project(name, release);
      return last_exit_code() == EXIT_SUCCESS ? operation_status::success : operation_status::error;
    }
    
    auto install(bool release) const -> operation_status {
      if (!is_path_already_exist_and_not_empty(path_)) return operation_status::not_exist;
      change_current_directory current_directory {xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(build_path(), release ? "Release" : "Debug") : build_path()};
      build("install", false, release);
      return last_exit_code() == EXIT_SUCCESS ? operation_status::success : operation_status::error;
    }
    
    auto open(bool release) const -> xtd::string {
      if (!is_path_already_exist_and_not_empty(path_)) return xtd::string::format("Path {} does not exists or is empty! Open project aborted.", path_);
      change_current_directory current_directory {xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(build_path(), release ? "Release" : "Debug") : build_path()};
      generate_project(release);
      if (last_exit_code() != EXIT_SUCCESS) return "Generation error! Open project aborted.";
      auto xtdc_default_ide = xtd::environment::get_environment_variable("XTDC_DEFAULT_IDE");
      if (!xtd::string::is_empty(xtdc_default_ide)) {
        if (xtdc_default_ide == "devenv") launch_process(xtd::string::format("{}.sln{}", xtd::io::path::combine(build_path(), get_name(release)), xtd::io::file::exists(xtd::string::format("{}.slnx", xtd::io::path::combine(build_path(), get_name(release)))) ? "x" :""), true, false, true);
        else launch_process(xtdc_default_ide, path_, false, false, true);
      } else if (xtd::environment::os_version().is_windows_platform()) launch_process(xtd::string::format("{}.sln{}", xtd::io::path::combine(build_path(), get_name(release)), xtd::io::file::exists(xtd::string::format("{}.slnx", xtd::io::path::combine(build_path(), get_name(release)))) ? "x" :""), true, false, true);
      else if (xtd::environment::os_version().is_macos_platform()) launch_process(xtd::string::format("{}.xcodeproj", xtd::io::path::combine(build_path(), get_name(release))), true, false, true);
      else {
        if (xtd::io::file::exists("/usr/bin/code")) launch_process("code", path_, false, false, true);
        else if (xtd::io::file::exists("/usr/bin/gvim")) launch_process("gvim", path_, false, false, true);
        else if (xtd::io::file::exists("/usr/bin/vim")) launch_process("vim", path_, false, false, true);
        else if (xtd::io::file::exists("/usr/bin/kdevelop")) launch_process("kdevelop", path_, false, false, true);
        else if (xtd::io::file::exists("/usr/bin/qtcreator")) launch_process("qtcreator", path_, false, false, true);
        else return xtd::string::format("{0}The project {1} has not been opened bacause no IDE has been found!{0}", xtd::environment::new_line(), get_name(release));
      }
      return xtd::string::format("{0}The project {1} was opened successfully.{0}", xtd::environment::new_line(), get_name(release));
    }
    
    auto update(const xtd::string& target, bool release) const -> xtd::string {
      if (!is_path_already_exist_and_not_empty(path_)) return xtd::string::format("Path {} does not exists or is empty! Update project aborted.", path_);
      change_current_directory current_directory {build_path()};
      generate_project(target, release);
      if (last_exit_code() != EXIT_SUCCESS) return "Generation error! Update project aborted.";
      return xtd::string::format("{0}The roject {1} was updated sucessfully.{0}", xtd::environment::new_line(), get_name(release));
    }
    
    auto run(const xtd::string& target, bool release, bool no_wait, xtd::collections::generic::list<xtd::string>& args) const -> xtd::string {
      if (!is_path_already_exist_and_not_empty(path_)) return xtd::string::format("Path {} does not exists or is empty! Run project aborted.", path_);
      
      build(target, false, release, false);
      if (last_exit_code() != EXIT_SUCCESS) return "Build error! Run project aborted.";
      
      auto current_directory = change_current_directory {xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(build_path(), release ? "Release" : "Debug") : build_path()};
      auto target_path = xtd::string::is_empty(target) ? get_first_target_path(release) : get_target_path(target, release);
      if (!((xtd::environment::os_version().is_macos_platform() && is_gui(target_path) && xtd::io::directory::exists(target_path)) || xtd::io::file::exists(target_path))) return xtd::string::format("The target \"{}\" does not exist! Run project aborted.", target_path);

      auto process = xtd::diagnostics::process {};
      process.start_info(xtd::diagnostics::process_start_info(target_path, xtd::string::join(" ", args.select([](auto arg) {return arg.contains(' ') ? arg.quoted() : arg;}))));
      process.start_info().use_shell_execute(xtd::environment::os_version().is_macos_platform() && is_gui(target_path));
      process.start_info().create_no_window(is_gui(target_path));
      //xtd::console::write_line("execute : \"{}\" with arguments \"{}\"", process.start_info().file_name(), process.start_info().arguments());
      process.start();
      if (!no_wait) process.wait_for_exit();
      return "";
    }
    
    auto targets(bool release) const -> const xtd::collections::generic::list<xtd::string>& {
      static auto targets = xtd::collections::generic::list<xtd::string> {};
      if (targets.count()) return targets;

      for (const auto& line : get_system_information(release))
        if (line.index_of("_BINARY_DIR:STATIC=") != xtd::string::npos)
          targets.add(line.substring(0, line.index_of("_BINARY_DIR:STATIC=")));
      return targets;
    }
    
    auto test(bool release) const -> xtd::string {
      if (!is_path_already_exist_and_not_empty(path_)) return xtd::string::format("Path {} does not exists or is empty! Test project aborted.", path_);
      change_current_directory current_directory {xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(build_path(), release ? "Release" : "Debug") : build_path()};
      build("", false, release);
      if (last_exit_code() != EXIT_SUCCESS) return "Build error! Test project aborted.";
      launch_process("ctest", xtd::string::format("--output-on-failure --build-config {}", release ? "release" : "debug"), false, true);
      return "";
    }
    
    auto uninstall(bool release) const -> xtd::string {
      if (!is_path_already_exist_and_not_empty(path_)) return xtd::string::format("Path {} does not exists or is empty! Uninstall project aborted.", path_);
      if (!xtd::io::file::exists(xtd::io::path::combine(xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(build_path(), release ? "Release" : "Debug") : build_path(), "install_manifest.txt"))) return xtd::string::format("File {} does not exists! Uninstall project aborted.", xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(build_path(), release ? "Release" : "Debug") : xtd::io::path::combine(build_path(), "install_manifest.txt"));
      change_current_directory current_directory {xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(build_path(), release ? "Release" : "Debug") : build_path()};
      
      for (const auto& system_file : xtd::io::file::read_all_lines(xtd::io::path::combine((xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(build_path(), release ? "Release" : "Debug") : build_path()), "install_manifest.txt"))) {
        if (xtd::io::directory::exists(system_file)) xtd::io::directory::remove(system_file, true);
        else if (xtd::io::file::exists(system_file)) {
          if (xtd::environment::os_version().is_macos_platform() && system_file.contains("Contents/MacOS")) xtd::io::directory::remove(system_file.remove(system_file.index_of("Contents/MacOS")), true);
          else xtd::io::file::remove(system_file);
        }
      }
      
      xtd::io::file::remove(xtd::io::path::combine(xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(build_path(), release ? "Release" : "Debug") : build_path(), "install_manifest.txt"));
      return xtd::string::format("{0}The project {1} was uninstalled successfully.{0}", xtd::environment::new_line(), path_);
    }
    
  private:
    auto get_name(bool release) const -> const xtd::string& {
      static auto name = xtd::string {};
      if (!xtd::string::is_empty(name)) return name;

      for (const auto& line : get_system_information(release)) {
        if (line.starts_with("CMAKE_PROJECT_NAME:STATIC=")) {
          name = line.replace("CMAKE_PROJECT_NAME:STATIC=", xtd::string::empty_string);
          break;
        }
      }
      if (xtd::string::is_empty(name)) name = xtd::io::path::get_file_name(path_);
      return name;
    }
    
    auto get_target_path(const xtd::string& target, bool release) const -> const xtd::string& {
      static auto target_paths = xtd::collections::generic::dictionary<xtd::string, xtd::string> {};
      if (target_paths.contains_key(target)) return target_paths[target];

      for (const auto& line : get_system_information(release))
        if (line.starts_with(xtd::string::format("{}_BINARY_DIR:STATIC=", target))) {
          target_paths[target] = make_platform_target_path(line.replace(xtd::string::format("{}_BINARY_DIR:STATIC=", target), xtd::string::empty_string), target, release);
          return target_paths[target];
        }
      
      if (xtd::environment::os_version().is_linux()) target_paths[target] = xtd::io::path::combine(build_path(), release ? "Release" : "Debug", target);
      else target_paths[target] = xtd::io::path::combine(build_path(), release ? "Release" : "Debug", target, target);
      return target_paths[target];
    }

    static auto get_toolchain() noexcept -> xtd::string {
      constexpr auto vcpkg_root = "VCPKG_ROOT";
      const auto& envs = xtd::environment::get_environment_variables();

      if (!envs.contains_key(vcpkg_root)) return "";
      auto toolchain = xtd::io::path::combine(envs[vcpkg_root], "scripts", "buildsystems", "vcpkg.cmake");
      if (!xtd::io::file::exists(toolchain)) return "";
      return " --toolchain=" + toolchain.quoted();
    }

    auto get_first_target_path(bool release) const -> const xtd::string& {
      static auto first_target_path = xtd::string {};
      if (first_target_path != "") return first_target_path;

      for (const auto& line : get_system_information(release))
        if (line.index_of("_BINARY_DIR:STATIC=") != xtd::string::npos) {
          first_target_path = make_platform_target_path(line.replace(xtd::string::format("{}_BINARY_DIR:STATIC=", line.substring(0, line.index_of("_BINARY_DIR:STATIC="))), xtd::string::empty_string), line.substring(0, line.index_of("_BINARY_DIR:STATIC=")), release);
          return first_target_path;
        }

      if (xtd::environment::os_version().is_windows_platform()) first_target_path = xtd::io::path::combine(build_path(), xtd::io::path::get_file_name(path_), release ? "Release" : "Debug", xtd::io::path::get_file_name(path_));
      else if (xtd::environment::os_version().is_macos_platform()) first_target_path = xtd::io::path::combine(build_path(), release ? "Release" : "Debug", xtd::io::path::get_file_name(path_), xtd::io::path::get_file_name(path_));
      else {
        auto target_path = xtd::io::path::combine(build_path(), release ? "Release" : "Debug", xtd::io::path::get_file_name(path_), xtd::io::path::get_file_name(path_));
        if (xtd::io::file::exists(target_path)) first_target_path = target_path;
        else first_target_path = xtd::io::path::combine(build_path(), release ? "Release" : "Debug", xtd::io::path::get_file_name(path_));
      }
      return first_target_path;
    }
    
    auto make_platform_target_path(const xtd::string& path, const xtd::string& target, bool release) const -> xtd::string {
      if (xtd::environment::os_version().is_windows_platform() && xtd::io::file::exists(xtd::io::path::combine(path, release ? "Release" : "Debug", xtd::string::format("{}.exe", target)))) return xtd::io::path::combine(path, release ? "Release" : "Debug", xtd::string::format("{}.exe", target));
      if (xtd::environment::os_version().is_windows_platform() && xtd::io::file::exists(xtd::io::path::combine(path, target, release ? "Release" : "Debug", xtd::string::format("{}.exe", target)))) return xtd::io::path::combine(path, target, release ? "Release" : "Debug", xtd::string::format("{}.exe", target));
      if (xtd::environment::os_version().is_macos_platform() && xtd::io::directory::exists(xtd::io::path::combine(path, release ? "Release" : "Debug", xtd::string::format("{}.app", target)))) return xtd::io::path::combine(path, release ? "Release" : "Debug", xtd::string::format("{}.app", target));
      if (xtd::environment::os_version().is_macos_platform() && xtd::io::directory::exists(xtd::io::path::combine(path, target, release ? "Release" : "Debug", xtd::string::format("{}.app", target)))) return xtd::io::path::combine(path, target, release ? "Release" : "Debug", xtd::string::format("{}.app", target));
      if (xtd::environment::os_version().is_macos_platform() && xtd::io::file::exists(xtd::io::path::combine(path, release ? "Release" : "Debug", target))) return xtd::io::path::combine(path, release ? "Release" : "Debug", target);
      if (xtd::environment::os_version().is_macos_platform() && xtd::io::file::exists(xtd::io::path::combine(path, target, release ? "Release" : "Debug", target))) return xtd::io::path::combine(path, target, release ? "Release" : "Debug", target);
      if (xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() && xtd::io::file::exists(xtd::io::path::combine(path, target))) return xtd::io::path::combine(path, target);
      return "";
    }
    
    auto is_windows_gui_app(const xtd::string& path) const -> bool {
      if (!xtd::io::file::exists(path)) return false;
      auto bytes = xtd::io::file::read_all_bytes(path);
      // read PE Format : https://docs.microsoft.com/en-us/windows/win32/debug/pe-format
      if (bytes[0] != 'M' || bytes[1] != 'Z') return false;
      return xtd::bit_converter::to_uint16(bytes, xtd::bit_converter::to_uint16(bytes, 0x3C) + 92) == 2;
    }
    
    auto is_linux_gui_app(const xtd::string& path) const -> bool {
      if (!xtd::io::file::exists(path)) return false;
      auto config_file = xtd::io::path::combine({xtd::environment::get_folder_path(xtd::environment::special_folder::home), ".local", "share", "applications", xtd::string::format("{}.desktop", xtd::io::path::get_file_name(path))});
      if (!xtd::io::file::exists(config_file)) return false;
      auto lines = xtd::io::file::read_all_lines(config_file);
      for (const auto& line : lines)
        if (line.to_lower() == "terminael=false") return true;
      return false;
    }
    
    auto is_macos_gui_app(const xtd::string& path) const -> bool {
      return xtd::io::path::has_extension(path) && xtd::io::path::get_extension(path) == ".app";
    }
    
    auto is_gui(const xtd::string& path) const -> bool {
      if (xtd::environment::os_version().is_windows_platform()) return is_windows_gui_app(path);
      if (xtd::environment::os_version().is_macos_platform()) return is_macos_gui_app(path);
      return is_linux_gui_app(path);
    }
    
    auto get_system_information(bool release) const -> const xtd::collections::generic::list<xtd::string>& {
      static auto system_information = xtd::collections::generic::list<xtd::string> {};
      static auto exception_throwed = false;
      if (exception_throwed || system_information.count() != 0) return system_information;
      auto build_dir = xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform() ? xtd::io::path::combine(build_path(), release ? "Release" : "Debug") : build_path();
      try {
        if (!xtd::io::file::exists(xtd::io::path::combine(build_dir, "xtd_si.txt"))) {
          auto current_directory = change_current_directory {build_dir};
          launch_process("cmake", xtd::string {"--system-information xtd_si.txt"}, false, false);
        }
      } catch (...) {
        exception_throwed = true;
      }
      if (xtd::io::file::exists(xtd::io::path::combine(build_dir, "xtd_si.txt")))
        system_information = xtd::io::file::read_all_lines(xtd::io::path::combine(build_dir, "xtd_si.txt"));
      return system_information;
    }
    
    auto build_path() const -> xtd::string {return xtd::io::path::combine(path_, "build");}
    auto last_exit_code() const -> xtd::int32 {return last_exit_code_;}
    
    auto create_blank_solution(const xtd::string& name, project_sdk sdk, project_language language, bool create_solution) -> void {
      switch (sdk) {
        case project_sdk::xtd: xtd_blank_solution_project(path_).create(name, create_solution); break;
          //case project_sdk::xtd_c: xtd_blank_solution_project(path_).create(name, create_solution); break;
        default: std::map<project_language, xtd::action<const xtd::string&, bool>> {
          {project_language::c, {blank_solution_project {path_}, &blank_solution_project::create}},
          {project_language::cpp, {blank_solution_project {path_}, &blank_solution_project::create}},
          {project_language::csharp, {blank_solution_project {path_}, &blank_solution_project::create}},
          {project_language::objectivec, {blank_solution_project {path_}, &blank_solution_project::create}},
          {project_language::objectivecpp, {blank_solution_project {path_}, &blank_solution_project::create}},
          {project_language::swift, {blank_solution_project {path_}, &blank_solution_project::create}},
        } [language](name, create_solution); break;
      }
    }
    
    auto create_console(const xtd::string& name, project_sdk sdk, project_language language, bool create_solution) const -> void {
      switch (sdk) {
        case project_sdk::xtd: xtd_console_project(path_).create(name, create_solution); break;
        //case project_sdk::xtd_c: xtd_c_console_project(path_).create(name, create_solution); break;
        default: std::map<project_language, xtd::action<const xtd::string&, bool>> {
          {project_language::c, {c_console_project {path_}, &c_console_project::create}},
          {project_language::cpp, {cpp_console_project {path_}, &cpp_console_project::create}},
          {project_language::csharp, {csharp_console_project {path_}, &csharp_console_project::create}},
          {project_language::objectivec, {objectivec_console_project {path_}, &objectivec_console_project::create}},
          {project_language::objectivecpp, {objectivecpp_console_project {path_}, &objectivecpp_console_project::create}},
          {project_language::swift, {swift_console_project {path_}, &swift_console_project::create}},
        } [language](name, create_solution); break;
      }
    }
    
    auto create_gui(const xtd::string& name, project_sdk sdk, project_language language, bool create_solution) const -> void {
      std::map<project_sdk, xtd::action<const xtd::string&, bool>> {
        {project_sdk::appkit, {appkit_gui_project {path_}, &appkit_gui_project::create}},
        {project_sdk::appkit_c, {appkit_c_gui_project {path_}, &appkit_c_gui_project::create}},
        {project_sdk::appkit_cpp, {appkit_cpp_gui_project {path_}, &appkit_cpp_gui_project::create}},
        {project_sdk::fltk, {fltk_gui_project {path_}, &fltk_gui_project::create}},
        {project_sdk::gtk, {gtk_gui_project {path_}, &gtk_gui_project::create}},
        {project_sdk::gtk_c, {gtk_c_gui_project {path_}, &gtk_c_gui_project::create}},
        {project_sdk::gtkmm, {gtkmm_gui_project {path_}, &gtkmm_gui_project::create}},
        {project_sdk::qt, {qt_gui_project {path_}, &qt_gui_project::create}},
        {project_sdk::swiftui, {swiftui_gui_project {path_}, &swiftui_gui_project::create}},
        {project_sdk::win32, {win32_gui_project {path_}, &win32_gui_project::create}},
        {project_sdk::win32_c, {win32_c_gui_project {path_}, &win32_c_gui_project::create}},
        {project_sdk::winforms, {winforms_gui_project {path_}, &winforms_gui_project::create}},
        {project_sdk::wpf, {wpf_gui_project {path_}, &wpf_gui_project::create}},
        {project_sdk::wxwidgets, {wxwidgets_gui_project {path_}, &wxwidgets_gui_project::create}},
        {project_sdk::xtd, {xtd_gui_project {path_}, &xtd_gui_project::create}},
        //{project_sdk::xtd_c, {xtd_c_gui_project {path_}, &xtd_c_gui_project::create}}
      } [sdk](name, create_solution);
    }
    
    auto create_shared_library(const xtd::string& name, project_sdk sdk, project_language language, bool create_solution) const -> void {
      switch (sdk) {
        case project_sdk::xtd: xtd_shared_library_project(path_).create(name, create_solution); break;
        //case project_sdk::xtd_c: xtd_c_shared_library_project(path_).create(name, create_solution); break;
        default: std::map<project_language, xtd::action<const xtd::string&, bool>> {
          {project_language::c, {c_shared_library_project {path_}, &c_shared_library_project::create}},
          {project_language::cpp, {cpp_shared_library_project {path_}, &cpp_shared_library_project::create}},
          {project_language::csharp, {csharp_shared_library_project {path_}, &csharp_shared_library_project::create}},
          {project_language::objectivec, {objectivec_shared_library_project {path_}, &objectivec_shared_library_project::create}},
          {project_language::objectivecpp, {objectivecpp_shared_library_project {path_}, &objectivecpp_shared_library_project::create}},
          {project_language::swift, {swift_shared_library_project {path_}, &swift_shared_library_project::create}},
        } [language](name, create_solution); break;
      }
    }
    
    auto create_static_library(const xtd::string& name, project_sdk sdk, project_language language, bool create_solution) const -> void {
      switch (sdk) {
        case project_sdk::xtd: xtd_static_library_project(path_).create(name, create_solution); break;
        //case project_sdk::xtd_c: xtd_c_static_library_project(path_).create(name, create_solution); break;
        default: std::map<project_language, xtd::action<const xtd::string&, bool>> {
          {project_language::c, {c_static_library_project {path_}, &c_static_library_project::create}},
          {project_language::cpp, {cpp_static_library_project {path_}, &cpp_static_library_project::create}},
          {project_language::objectivec, {objectivec_static_library_project {path_}, &objectivec_static_library_project::create}},
          {project_language::objectivecpp, {objectivecpp_static_library_project {path_}, &objectivecpp_static_library_project::create}},
          {project_language::swift, {swift_static_library_project {path_}, &swift_static_library_project::create}},
        } [language](name, create_solution); break;
      }
    }
    
    auto create_unit_test_application(const xtd::string& name, project_sdk sdk, project_language language, bool create_solution) const -> void {
      std::map<project_sdk, xtd::action<const xtd::string&, bool>> {
        {project_sdk::catch2, {catch2_unit_test_application_project {path_}, &catch2_unit_test_application_project::create}},
        {project_sdk::gtest, {gtest_unit_test_application_project {path_}, &gtest_unit_test_application_project::create}},
        {project_sdk::xtd, {xtd_unit_test_application_project {path_}, &xtd_unit_test_application_project::create}},
        //{project_sdk::xtd_c, {xtd_c_unit_test_application_project {path_}, &xtd_c_unit_test_application_project::create}}
      } [sdk](name, create_solution);
    }
    
    auto create_doxygen_txt(const xtd::string& name) const -> void {
      xtd::io::file::write_all_text(xtd::io::path::combine(path_, ".doxygen.txt"), xtd::io::path::combine(xtd::environment::get_folder_path(xtd::environment::special_folder::xtd_resources), "texts", "doxygen.txt"));
    }
    
    auto create_readme_md(const xtd::string& name) const -> void {
      xtd::array<xtd::string> lines {
        xtd::string::format("# {}", name),
      };
      xtd::io::file::write_all_lines(xtd::io::path::combine(path_, "README.md"), lines);
    }
    
    auto generate_blank_solution(const xtd::string& name, project_sdk sdk, project_language language) -> void {
      switch (sdk) {
        case project_sdk::xtd: xtd_blank_solution_project(path_).generate(name); break;
          //case project_sdk::xtd_c: xtd_blank_solution_project(path_).generate(name); break;
        default: std::map<project_language, xtd::action<const xtd::string&>> {
          {project_language::c, {blank_solution_project {path_}, &blank_solution_project::generate}},
          {project_language::cpp, {blank_solution_project {path_}, &blank_solution_project::generate}},
          {project_language::csharp, {blank_solution_project {path_}, &blank_solution_project::generate}},
          {project_language::objectivec, {blank_solution_project {path_}, &blank_solution_project::generate}},
          {project_language::objectivecpp, {blank_solution_project {path_}, &blank_solution_project::generate}},
          {project_language::swift, {blank_solution_project {path_}, &blank_solution_project::generate}},
        } [language](name); break;
      }
    }
    
    auto generate_console(const xtd::string& name, project_sdk sdk, project_language language) const -> void {
      switch (sdk) {
        case project_sdk::xtd: xtd_console_project(path_).generate(name); break;
        //case project_sdk::xtd_c: xtd_c_console_project(path_).generate(name); break;
        default: std::map<project_language, xtd::action<const xtd::string&>> {
          {project_language::c, {c_console_project {path_}, &c_console_project::generate}},
          {project_language::cpp, {cpp_console_project {path_}, &cpp_console_project::generate}},
          {project_language::csharp, {csharp_console_project {path_}, &csharp_console_project::generate}},
          {project_language::objectivec, {objectivec_console_project {path_}, &objectivec_console_project::generate}},
          {project_language::objectivecpp, {objectivecpp_console_project {path_}, &objectivecpp_console_project::generate}},
          {project_language::swift, {swift_console_project {path_}, &swift_console_project::generate}},
          } [language](name); break;
      }
    }
    
    auto generate_gui(const xtd::string& name, project_sdk sdk, project_language language) const -> void {
      std::map<project_sdk, xtd::action<const xtd::string&>> {
        {project_sdk::appkit, {appkit_gui_project {path_}, &appkit_gui_project::generate}},
        {project_sdk::appkit_c, {appkit_c_gui_project {path_}, &appkit_c_gui_project::generate}},
        {project_sdk::appkit_cpp, {appkit_cpp_gui_project {path_}, &appkit_cpp_gui_project::generate}},
        {project_sdk::fltk, {fltk_gui_project {path_}, &fltk_gui_project::generate}},
        {project_sdk::gtk, {gtk_gui_project {path_}, &gtk_gui_project::generate}},
        {project_sdk::gtk_c, {gtk_c_gui_project {path_}, &gtk_c_gui_project::generate}},
        {project_sdk::gtkmm, {gtkmm_gui_project {path_}, &gtkmm_gui_project::generate}},
        {project_sdk::qt, {qt_gui_project {path_}, &qt_gui_project::generate}},
        {project_sdk::swiftui, {swiftui_gui_project {path_}, &swiftui_gui_project::generate}},
        {project_sdk::win32, {win32_gui_project {path_}, &win32_gui_project::generate}},
        {project_sdk::win32_c, {win32_c_gui_project {path_}, &win32_c_gui_project::generate}},
        {project_sdk::winforms, {winforms_gui_project {path_}, &winforms_gui_project::generate}},
        {project_sdk::wpf, {wpf_gui_project {path_}, &wpf_gui_project::generate}},
        {project_sdk::wxwidgets, {wxwidgets_gui_project {path_}, &wxwidgets_gui_project::generate}},
        {project_sdk::xtd, {xtd_gui_project {path_}, &xtd_gui_project::generate}},
        //{project_sdk::xtd_c, {xtd_c_gui_project {path_}, &xtd_c_gui_project::generate}},
      } [sdk](name);
    }
    
    auto generate_shared_library(const xtd::string& name, project_sdk sdk, project_language language) const -> void {
      switch (sdk) {
        case project_sdk::xtd: xtd_shared_library_project(path_).generate(name); break;
        //case project_sdk::xtd_c: xtd_c_shared_library_project(path_).generate(name); break;
        default: std::map<project_language, xtd::action<const xtd::string&>> {
          {project_language::c, {c_shared_library_project {path_}, &c_shared_library_project::generate}},
          {project_language::cpp, {cpp_shared_library_project {path_}, &cpp_shared_library_project::generate}},
          {project_language::csharp, {csharp_shared_library_project {path_}, &csharp_shared_library_project::generate}},
          {project_language::objectivec, {objectivec_shared_library_project {path_}, &objectivec_shared_library_project::generate}},
          {project_language::objectivecpp, {objectivecpp_shared_library_project {path_}, &objectivecpp_shared_library_project::generate}},
          {project_language::swift, {swift_shared_library_project {path_}, &swift_shared_library_project::generate}},
        } [language](name); break;
      }
    }
    
    auto generate_static_library(const xtd::string& name, project_sdk sdk, project_language language) const -> void {
      switch (sdk) {
        case project_sdk::xtd: xtd_static_library_project(path_).generate(name); break;
        //case project_sdk::xtd_c: xtd_c_static_library_project(path_).generate(name); break;
        default: std::map<project_language, xtd::action<const xtd::string&>> {
          {project_language::c, {c_static_library_project {path_}, &c_static_library_project::generate}},
          {project_language::cpp, {cpp_static_library_project {path_}, &cpp_static_library_project::generate}},
          {project_language::objectivec, {objectivec_static_library_project {path_}, &objectivec_static_library_project::generate}},
          {project_language::objectivecpp, {objectivecpp_static_library_project {path_}, &objectivecpp_static_library_project::generate}},
          {project_language::swift, {swift_static_library_project {path_}, &swift_static_library_project::generate}},
        } [language](name); break;
      }
    }
    
    auto generate_unit_test_application(const xtd::string& name, project_sdk sdk, project_language language) const -> void {
      std::map<project_sdk, xtd::action<const xtd::string&>> {
        {project_sdk::catch2, {catch2_unit_test_application_project {path_}, &catch2_unit_test_application_project::generate}},
        {project_sdk::gtest, {gtest_unit_test_application_project {path_}, &gtest_unit_test_application_project::generate}},
        {project_sdk::xtd, {xtd_unit_test_application_project {path_}, &xtd_unit_test_application_project::generate}},
        //{project_sdk::xtd_c, {xtd_c_unit_test_application_project {path_}, &xtd_c_unit_test_application_project::generate}}
      } [sdk](name);
    }
    
    auto generate_project(bool release, bool verbose = true) const -> void {generate_project(xtd::io::path::get_file_name(path_), release, verbose);}
    
    auto generate_project(xtd::string name, bool release, bool verbose = true) const -> void {
      bool first_generation = !xtd::io::directory::exists(build_path());
      xtd::io::directory::create_directory(build_path());
      change_current_directory current_directory {build_path()};
      if (!first_generation && xtd::string::is_empty(name)) name = get_name(release);
      if (xtd::environment::os_version().is_windows_platform() && (first_generation || (!xtd::io::file::exists(xtd::io::path::combine(build_path(), xtd::string::format("{}.slnx", name))) && !xtd::io::file::exists(xtd::io::path::combine(build_path(), xtd::string::format("{}.sln", name))))))
        launch_process("cmake", xtd::string::format("-S {} -B {}{}", path_, build_path(), get_toolchain()), false, verbose);
      else if (xtd::environment::os_version().is_macos_platform() && (first_generation || !xtd::io::directory::exists(xtd::io::path::combine(build_path(), xtd::string::format("{}.xcodeproj", name))))) {
        launch_process("cmake", xtd::string::format("-S {} -B {} -G \"Xcode\"{}", path_, build_path(), get_toolchain()), false, verbose);
        set_cmake_syntax_highlighting_to_xcode(release, false);
      } else if (xtd::environment::os_version().is_unix_platform() && !xtd::environment::os_version().is_macos_platform()) {
        if (first_generation || !xtd::io::file::exists(xtd::io::path::combine(build_path(), "Debug", "Makefile"))) {
          xtd::io::directory::create_directory(xtd::io::path::combine(build_path(), "Debug"));
          change_current_directory current_directory_debug {xtd::io::path::combine(build_path(), "Debug")};
          launch_process("cmake", xtd::string::format("-S {} -B {} -G \"Unix Makefiles\"{}", path_, xtd::io::path::combine(build_path(), "Debug"), get_toolchain()), false, verbose);
        }
        
        if (first_generation || !xtd::io::file::exists(xtd::io::path::combine(build_path(), "Release", "Makefile"))) {
          xtd::io::directory::create_directory(xtd::io::path::combine(build_path(), "Release"));
          change_current_directory current_directory_release {xtd::io::path::combine(build_path(), "Release")};
          launch_process("cmake", xtd::string::format("-S {} -B {} -G \"Unix Makefiles\"", path_, xtd::io::path::combine(build_path(), "Release"), get_toolchain()), false, verbose);
        }
      }
    }
    
    auto is_path_already_exist_and_not_empty(const xtd::string& path) const -> bool {
      if (!xtd::io::directory::exists(path_)) return false;
      if (xtd::io::directory::get_file_system_entries(path_).length() == 0) return false;
      if (xtd::environment::os_version().is_macos_platform() && xtd::io::directory::get_file_system_entries(path_).length() == 1 && xtd::io::directory::get_file_system_entries(path_, ".DS_Store").length() == 1) return false;
      return true;
    }
    
    auto launch_process(const xtd::string& file_name) const -> xtd::string {return launch_process(file_name, false);}
    auto launch_process(const xtd::string& file_name, bool shell_execute) const -> xtd::string {return launch_process(file_name, shell_execute, false);}
    auto launch_process(const xtd::string& file_name, bool shell_execute, bool verbose) const -> xtd::string {return launch_process(file_name, xtd::string::empty_string, shell_execute, verbose);}
    auto launch_process(const xtd::string& file_name, bool shell_execute, bool verbose, bool no_wait) const -> xtd::string {return launch_process(file_name, xtd::string::empty_string, shell_execute, verbose, no_wait);}
    auto launch_process(const xtd::string& file_name, const xtd::string& arguments) const -> xtd::string {return launch_process(file_name, arguments, false);}
    auto launch_process(const xtd::string& file_name, const xtd::string& arguments, bool shell_execute) const -> xtd::string {return launch_process(file_name, arguments, shell_execute, false);}
    auto launch_process(const xtd::string& file_name, const xtd::string& arguments, bool shell_execute, bool verbose) const -> xtd::string {return launch_process(file_name, arguments, shell_execute, verbose, false);}
    auto launch_process(const xtd::string& file_name, const xtd::string& arguments, bool shell_execute, bool verbose, bool no_wait) const -> xtd::string {
      auto process = xtd::diagnostics::process {};
      auto output = xtd::string {};
      process.start_info({file_name, arguments});
      process.start_info().use_shell_execute(shell_execute);
      process.start_info().redirect_standard_output(!shell_execute && !verbose);
      process.start_info().redirect_standard_error(!shell_execute && !verbose);
      if (!process.start())
        last_exit_code_ = EXIT_FAILURE;
      else if (!no_wait) {
        if (!shell_execute && !verbose)
          output = stream_reader {process.standard_output()}.read_to_end();
        if (!shell_execute && !verbose)
          [[maybe_unused]] auto _ = stream_reader {process.standard_error()}.read_to_end();
        process.wait_for_exit();
        last_exit_code_ = process.exit_code();
      }
      return output;
    }
    
    auto set_cmake_syntax_highlighting_to_xcode(bool release, bool verbose = false) const -> void {
      try {
        launch_process("python3", xtd::string {"--version"}, false, verbose);
      } catch (...) {
        last_exit_code_ = EXIT_FAILURE;
      }
      if (last_exit_code() == EXIT_SUCCESS) {
        xtd::io::file::write_all_lines(xtd::io::path::combine(build_path(), "xcmake.py"), {
          R"(# xcmake.py)",
          R"(# ---------)",
          R"(# A lightweight, python3 script for macOS C++ developers that adds syntax highlighting to CMake files (CMakeLists.txt and *.cmake) inside Xcode projects.)",
          R"(# )",
          R"(# Copyright (c) 2026 Gammasoft. All rights reserved.)",
          R"(# )",
          R"(# Usage: python3 xcmake.py [<project-path>/]<project-name>[.xcodeproj[/project.pbxproj]])",
          R"()",
          R"(import re)",
          R"(import sys)",
          R"()",
          R"(if len(sys.argv) < 2:)",
          R"(  sys.exit(1))",
          R"()",
          R"(pbxproj_path = sys.argv[1].rstrip('/'))",
          R"()",
          R"(if pbxproj_path.endswith('.xcodeproj'):)",
          R"(  pbxproj_path = os.path.join(pbxproj_path, 'project.pbxproj'))",
          R"(elif not pbxproj_path.endswith('.pbxproj'):)",
          R"(  pbxproj_path += '.xcodeproj/project.pbxproj')",
          R"()",
          R"(with open(pbxproj_path, 'r', encoding='utf-8') as f:)",
          R"(  content = f.read())",
          R"()",
          R"(def replace_file_type(match):)",
          R"(  line = match.group(0))",
          R"(  if 'lastKnownFileType' in line or 'explicitFileType' in line:)",
          R"(    return re.sub(r'(?:lastKnownFileType|explicitFileType)\s*=\s*[^;]+;', 'explicitFileType = sourcecode.make;', line))",
          R"(  return line)",
          R"()",
          R"(new_content = re.sub(r'[^\n]*isa = PBXFileReference;[^\n]*(?:CMakeLists\.txt|\.cmake)[^\n]*', replace_file_type, content))",
          R"()",
          R"(with open(pbxproj_path, 'w', encoding='utf-8') as f:)",
          R"(  f.write(new_content))"
        });
        launch_process("python3", xtd::string::format("{} {}", xtd::io::path::combine(build_path(), "xcmake.py"), xtd::io::path::combine(build_path(), get_name(release))), false, verbose);
      }
      last_exit_code_ = EXIT_SUCCESS;
    }

    mutable xtd::string path_ = xtd::environment::current_directory();
    mutable xtd::int32 last_exit_code_ = EXIT_SUCCESS;
  };
}

#pragma once
#include "base_project.hpp"

namespace xtdc_command {
  class xtd_gui_project : public base_project {
  public:
    explicit xtd_gui_project(const xtd::string& path) : base_project(path) {}
    
    void create(const xtd::string& name, bool create_solution) const {
      xtd::io::directory::create_directory(create_solution ? xtd::io::path::combine(current_path(), name, "properties") : xtd::io::path::combine(current_path(), "properties"));
      xtd::io::directory::create_directory(create_solution ? xtd::io::path::combine(current_path(), name, "resources") : xtd::io::path::combine(current_path(), "resources"));
      xtd::io::directory::create_directory(create_solution ? xtd::io::path::combine(current_path(), name, "src") : xtd::io::path::combine(current_path(), "src"));
      xtd::io::file::copy(xtd::io::path::combine(get_base_path(), "icons", "xtd_forms.icns"), xtd::io::path::combine(current_path(), (create_solution ? name : ""), "resources", xtd::string::format("{}.icns", name)));
      xtd::io::file::copy(xtd::io::path::combine(get_base_path(), "icons", "xtd_forms.ico"), xtd::io::path::combine(current_path(), (create_solution ? name : ""), "resources", xtd::string::format("{}.ico", name)));
      xtd::io::file::copy(xtd::io::path::combine(get_base_path(), "icons", "xtd_forms.png"), xtd::io::path::combine(current_path(), (create_solution ? name : ""), "resources", xtd::string::format("{}.png", name)));
      if (create_solution) create_solution_cmakelists_txt(name);
      create_target_properties(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
      create_assembly_info(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
      create_cmakelists_txt(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
      create_header(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
    }
    
    void generate(const xtd::string& name) const {
      generate_cmakelists_txt(name, current_path());
    }
    
  private:
    static xtd::string get_base_path() noexcept {return xtd::environment::get_folder_path(xtd::environment::special_folder::xtd_resources);}
    
    void create_solution_cmakelists_txt(const xtd::string& name) const {
      auto lines = xtd::array<xtd::string> {
        "cmake_minimum_required(VERSION 3.20)",
        "",
        "# Solution",
        xtd::string::format("project({} VERSION 1.0.0)", name),
        "find_package(xtd REQUIRED)",
        "",
        "# Install",
        "install_package()",
        "",
        "# Projects",
        xtd::string::format("add_projects({})", name),
      };
      xtd::io::file::write_all_lines(xtd::io::path::combine(current_path(), "CMakeLists.txt"), lines);
    }
    
    void create_target_properties(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "# Target properties file",
        "# ======================",
        "#",
        "# Contains target properties.",
        "# Change them to the values specific to your target.",
        "# For more information see [Target properties commands](https://gammasoft71.github.io/xtd/reference_guides/latest/_c_make_commands.html#TargetPropertiesCommandsSection).",
        "",
        "# Specifies the application categories.",
        "# Param : One or more additional categories to set.",
        "# If you don't specify the target_categories, the application has no category.",
        "# See [Desktop Entry Specification](https://specifications.freedesktop.org/desktop-entry/latest/)",
        "#target_categories(Utility)",
        "",
        "# Specifies the the base namespace for files added to the project.",
        "# If you don't specify the target_default_namespace, it will be the same of the project name.",
        xtd::string::format("#target_default_namespace(\"{}\")", name),
        "",
        "# Specifies if application is displaying in GNOME or KDE menu.",
        "# Param : `ON` is diplaying; otherwise `OFF`",
        "# By default the application is registered but not visible in the general menu.",
        "# See [Desktop Entry Specification](https://specifications.freedesktop.org/desktop-entry/latest/)",
        "#target_display(ON)",
        "",
        "# Specifies the icon file (.ico for Windows, icons for maOS and png or svg for linux) that you want to use as your program icon.",
        "# Param : The icon to set without extension. It can be empty.",
        "# Do not specify the extension of file. It's operation system dependant.",
        "# If you write multiplatform application you must have the specified file in ico, icons and png or svg formats.",
        xtd::string::format("target_icon(resources/{})", name),
        "",
        "# Specifies the name of the output file.",
        "# Param : The name to set.",
        "# If you don't specify the target_name, it will be the same of the project name.",
        xtd::string::format("#target_name(\"{}\")", name),
        "",
        "# Specify the application is registered in the system",
        "# Param : `ON` is registered; otherwise `OFF`",
        "# By default the application is registered but not visible in GNOME or KDE menu.",
        "# See [Desktop Entry Specification](https://specifications.freedesktop.org/desktop-entry/latest/)",
        "#target_registered(OFF)",
        "",
        "# Specifies the entry point to be called when the application is load.",
        "# Param 0 : The object that contains the entry point or tunit_main_ entry point for xtd unit test applications.",
        "# Param 1 : the object definition file. (optional if you use tunit_main_ as param 0)",
        "# Do not use `target_startup` if you use standard c++ main() method or if startup_(...) is present in your projet.",
        "# If specified the `properties/startup.cpp` file is generated.",
        xtd::string::format("target_startup(\"{}::program::main\" src/program.hpp)", name),
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "properties", "target_properties.cmake"), lines);
    }
    
    void create_cmakelists_txt(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "cmake_minimum_required(VERSION 3.20)",
        "",
        "# Project",
        xtd::string::format("project({})", name),
        "find_package(xtd REQUIRED)",
        "add_sources(src/program.hpp)",
        "target_type(GUI_APPLICATION)",
        "",
        "# Install",
        "install_component()",
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "CMakeLists.txt"), lines);
    }
    
    void create_assembly_info(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "# Assembly informations file",
        "# ==========================",
        "#",
        "# Remarks",
        "# Information about this assembly is defined by the following attributes.",
        "# Change them to the values specific to your project.",
        "# For more information see [Assembly informations commands](https://gammasoft71.github.io/xtd/reference_guides/latest/_c_make_commands.html#AssemblyInformationsCommandsSection).",
        "# If one or more assembly attributes are specified the `properties/assembly_info.cpp` file is generated.",
        "",
        "# Specifies a title for the assembly manifest. Corresponds to AssemblyTitleAttribute.",
        "# Param : The title to set.",
        xtd::string::format("assembly_title(\"{}\")", name),
        "",
        "# Specifies an optional description for the assembly manifest. Corresponds to AssemblyDescriptionAttribute.",
        "# Param : The description to set.",
        "assembly_description(\"\")",
        "",
        "# Specifies a configuration for the assembly manifest. Corresponds to AssemblyConfigurationAttribute."
        "# Param: The configuration to set.",
        "#assembly_configuration(\"Release Candidate\")",
        "",
        "# Specifies a company name for the assembly manifest. Corresponds to AssemblyCompanyAttribute."
        "# Param : The company name to set.",
        "assembly_company(\"\")",
        "",
        "# Specifies a product name for the assembly manifest. Corresponds to AssemblyProductAttribute.",
        "# Param : The product name to set.",
        xtd::string::format("assembly_product(\"{}\")", name),
        "",
        "# Specifies a copyright notice for the assembly manifest. Corresponds to AssemblyCopyrightAttribute.",
        "# Param : The copyright to set.",
        xtd::string::format("assembly_copyright(\"Copyright © YourCompanyName {}\")", xtd::date_time::now().year()),
        "",
        "# Specifies a trademark for the assembly manifest. Corresponds to AssemblyTrademarkAttribute.",
        "# Param : The trademark to set.",
        "assembly_trademark(\"\")",
        "",
        "# Specifies the culture for the assembly manifest. Corresponds to AssemblyConfigurationAttribute.",
        "# Param : The culture to set.",
        "#assembly_culture(\"en-US\")",
        "",
        "# Specifies an unique GUID that identifies the assembly. When you create a project, Visual Studio generates a GUID for the assembly. Corresponds to Guid.",
        "# Param : The guid to set.",
        "# The following GUID is for the ID of the typelib if this project is exposed to COM",
        xtd::string::format("assembly_guid(\"{}\")", xtd::guid::new_guid()),
        "",
        "# Specifies the version of the assembly. Corresponds to AssemblyVersionAttribute.",
        "# Param : The version to set (Major, Minor and build).",
        "# If not specify or empty or \"*\" the cmake project version is used.",
        "assembly_version(\"*\")",
        "",
        "# Specifies a version number that instructs the compiler to use a specific version for the Win32 file version resource. Corresponds to AssemblyFileVersionAttribute.",
        "# Param : The file version to set (Major, Minor and build).",
        "#assembly_file_version(\"1.0.0\")",
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "properties", "assembly_info.cmake"), lines);
    }
    
    void create_header(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "#pragma once",
        "#include <xtd/forms/application>",
        "#include <xtd/forms/form>",
        "",
        xtd::string::format("namespace {} {{", name),
        "  /// @brief Represents the main form.",
        "  class form1 : public form {",
        "  public:",
        "    form1() {",
        "      client_size({800, 450});",
        "      text(\"form1\");",
        "    }",
        "  };",
        "",
        "  /// @brief Represents the main class.",
        "  class program {",
        "  public:",
        "    /// @brief The main entry point for the application (see properties/target_properties.cmake).",
        "    static auto main() {",
        "      application::run(form1 {});",
        "    }",
        "  };",
        "}",
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "src", "program.hpp"), lines);
    }
    
    void generate_cmakelists_txt(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::collections::generic::list<xtd::string> {};
      lines.add("cmake_minimum_required(VERSION 3.20)");
      lines.add("");
      lines.add("# Project");
      lines.add(xtd::string::format("project({})", name));
      lines.add("find_package(xtd REQUIRED)");
      lines.add("add_sources(");
      auto [headers, sources] = get_cpp_sources(path, path);
      for (const auto& file : headers)
        lines.add(xtd::string::format("  {}", file));
      for (const auto& file : sources)
        lines.add(xtd::string::format("  {}", file));
      lines.add(")");
      lines.add("target_type(GUI_APPLICATION)");
      lines.add("");
      lines.add("# Install");
      lines.add("install_component()");
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "CMakeLists.txt"), lines);
    }
  };
}

#pragma once
#include "base_project.hpp"

namespace xtdc_command {
  class xtd_shared_library_project : public base_project {
  public:
    explicit xtd_shared_library_project(const xtd::string& path) : base_project(path) {}
    
    void create(const xtd::string& name, bool create_solution) const {
      xtd::io::directory::create_directory(create_solution ? xtd::io::path::combine(current_path(), name, "include") : xtd::io::path::combine(current_path(), "include"));
      xtd::io::directory::create_directory(create_solution ? xtd::io::path::combine(current_path(), name, "properties") : xtd::io::path::combine(current_path(), "properties"));
      xtd::io::directory::create_directory(create_solution ? xtd::io::path::combine(current_path(), name, "src") : xtd::io::path::combine(current_path(), "src"));
      if (create_solution) create_solution_cmakelists_txt(name);
      create_target_properties(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
      create_assembly_info(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
      create_cmakelists_txt(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
      create_include(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
      create_export(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
      create_source(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
    }
    
    void generate(const xtd::string& name) const {
      generate_cmakelists_txt(name, current_path());
    }
    
  private:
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
        "# Specifies the the base namespace for files added to the project.",
        "# If you don't specify the target_default_namespace, it will be the same of the project name.",
        xtd::string::format("#target_default_namespace(\"{}\")", name),
        "",
        "# Specifies the name of the output file.",
        "# Param : The name to set.",
        "# If you don't specify the target_name, it will be the same of the project name.",
        xtd::string::format("#target_name(\"{}\")", name),
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "properties", "target_properties.cmake"), lines);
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
    
    void create_cmakelists_txt(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "cmake_minimum_required(VERSION 3.20)",
        "",
        "# Project",
        xtd::string::format("project({})", name),
        "find_package(xtd REQUIRED)",
        "add_include_directories(include)",
        "add_sources(",
        "  include/class1.hpp",
        "  include/export.hpp",
        "  src/class1.cpp",
        ")",
        "target_type(SHARED_LIBRARY)",
        "",
        "# Install",
        "add_install_include_directories(include)",
        "install_component()",
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "CMakeLists.txt"), lines);
    }
    
    void create_include(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "#pragma once",
        "#include \"export.hpp\"",
        "",
        "/// @brief Represents the namespace that contains library objects.",
        xtd::string::format("namespace {} {{", name),
        "  /// @brief Represents the class1 class.",
        xtd::string::format("  class {}_export_ class1 {{", name.to_lower()),
        "  public:",
        "    /// @brief Initializes a new instance of the class1 class.",
        "    class1() = default;",
        "",
        "    // @brief Represent do_stuff method.",
        "    auto do_stuff() -> void;",
        "  };",
        "}",
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "include", "class1.hpp"), lines);
    }
    
    void create_export(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "#pragma once",
        "",
        "/// @cond",
        "#if defined(_WIN32)",
        xtd::string::format("#  if defined({}_EXPORT)", name.to_upper()),
        xtd::string::format("#    define {}_export_ __declspec(dllexport)", name.to_lower()),
        "#  else",
        xtd::string::format("#    define {}_export_ __declspec(dllimport)", name.to_lower()),
        "#  endif",
        "#else",
        xtd::string::format("#  if defined({}_EXPORT)", name.to_upper()),
        xtd::string::format("#    define {}_export_ __attribute__((visibility (\"default\")))", name.to_lower()),
        "#  else",
        xtd::string::format("#    define {}_export_", name.to_lower()),
        "#  endif",
        "#endif",
        "/// @endcond",
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "include", "export.hpp"), lines);
    }
    
    void create_source(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "#include \"../include/class1.hpp\"",
        "",
        xtd::string::format("using namespace {};", name),
        "",
        "auto class1::do_stuff() -> void {",
        "}",
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "src", "class1.cpp"), lines);
    }
    
    void generate_cmakelists_txt(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::collections::generic::list<xtd::string> {};
      lines.add("cmake_minimum_required(VERSION 3.20)");
      lines.add("");
      lines.add("# Project");
      lines.add(xtd::string::format("project({})", name));
      lines.add("find_package(xtd REQUIRED)");
      lines.add("add_include_directories(include)");
      lines.add("add_sources(");
      auto [headers, sources] = get_cpp_sources(path, path);
      for (const auto& file : headers)
        lines.add(xtd::string::format("  {}", file));
      for (const auto& file : sources)
        lines.add(xtd::string::format("  {}", file));
      lines.add(")");
      lines.add("target_type(SHARED_LIBRARY)");
      lines.add("");
      lines.add("# Install");
      lines.add("add_install_include_directories(include)");
      lines.add("install_component()");
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "CMakeLists.txt"), lines);
    }
  };
}

#pragma once
#include "base_project.hpp"

namespace xtdc_command {
  class objectivecpp_shared_library_project : public base_project {
  public:
    explicit objectivecpp_shared_library_project(const xtd::string& path) : base_project(path) {}
    
    void create(const xtd::string& name, bool create_solution) const {
      xtd::io::directory::create_directory(create_solution ? xtd::io::path::combine(current_path(), name, "include") : xtd::io::path::combine(current_path(), "include"));
      xtd::io::directory::create_directory(create_solution ? xtd::io::path::combine(current_path(), name, "src") : xtd::io::path::combine(current_path(), "src"));
      if (create_solution) create_solution_cmakelists_txt(name);
      create_cmakelists_txt(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
      create_header(name, create_solution ? xtd::io::path::combine(current_path(), name) : current_path());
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
        "",
        "# Projects",
        xtd::string::format("add_subdirectory({})", name),
      };
      xtd::io::file::write_all_lines(xtd::io::path::combine(current_path(), "CMakeLists.txt"), lines);
    }
    
    void create_cmakelists_txt(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "cmake_minimum_required(VERSION 3.20)",
        "",
        "# Project",
        xtd::string::format("project({} LANGUAGES OBJCXX)", name),
        "set(INCLUDES",
        "  include/Class1.h",
        "  include/Export.h",
        ")",
        "set(SOURCES",
        "  src/Class1.mm",
        ")",
        "source_group(include FILES ${INCLUDES})",
        "source_group(src FILES ${SOURCES})",
        xtd::string::format("add_definitions(-D{0}_EXPORT)", name.to_upper()),
        "",
        "# Options",
        "set_property(GLOBAL PROPERTY USE_FOLDERS ON)",
        "",
        "# Application properties",
        "add_library(${PROJECT_NAME} SHARED ${INCLUDES} ${SOURCES})",
        "target_include_directories(${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include> $<INSTALL_INTERFACE:include>)",
        "",
        "# Install",
        xtd::string::format("install(DIRECTORY include/. DESTINATION include/{})", name),
        xtd::string::format("file(WRITE ${{CMAKE_CURRENT_BINARY_DIR}}/{}Config.cmake", name),
        "  \"include(CMakeFindDependencyMacro)\\n\"",
        "  \"include(\\\"\\${CMAKE_CURRENT_LIST_DIR}/${PROJECT_NAME}.cmake\\\")\\n\"",
        "  \"\\n\"",
        xtd::string::format("  \"get_filename_component({}_INCLUDE_DIRS \\\"\\${{CMAKE_CURRENT_LIST_DIR}}/../include\\\" ABSOLUTE)\\n\"", name.to_upper()),
        xtd::string::format("  \"get_filename_component({}_LIBRARIES_DIRS \\\"\\${{CMAKE_CURRENT_LIST_DIR}}/../lib\\\" ABSOLUTE)\\n\"", name.to_upper()),
        "  \"\\n\"",
        xtd::string::format("  \"set({}_LIBRARIES {})\\n\"", name.to_upper(), name),
        xtd::string::format("  \"set({}_FOUND TRUE)\\n\"", name.to_upper()),
        ")",
        xtd::string::format("install(FILES ${{CMAKE_CURRENT_BINARY_DIR}}/{}Config.cmake DESTINATION cmake)", name),
        "install(TARGETS ${PROJECT_NAME} EXPORT ${PROJECT_NAME} DESTINATION lib)",
        "install(EXPORT ${PROJECT_NAME} DESTINATION cmake)",
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "CMakeLists.txt"), lines);
    }
    
    void create_export(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "#pragma once",
        xtd::string::format("#if defined({0}_EXPORT)", name.to_upper()),
        xtd::string::format("#  define {0}_export_ __attribute__((visibility (\"default\")))", name.to_lower()),
        "#else",
        xtd::string::format("#  define {0}_export_", name.to_lower()),
        "#endif",
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "include", "Export.h"), lines);
    }
    
    void create_header(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "#import \"Export.h\"",
        "#import <Foundation/Foundation.h>",
        "",
        "/// @brief Represents the Class1 class.",
        xtd::string::format("{0}_export_ @interface Class1 : NSObject", name.to_lower()),
        "- (instancetype)init;",
        "/// @brief Represent doStuff method.",
        "- (void)doStuff;",
        "@end",
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "include", "Class1.h"), lines);
    }
    
    void create_source(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::array<xtd::string> {
        "#import \"../include/Class1.h\"",
        "",
        "@implementation Class1",
        "- (instancetype)init {",
        "  return self;",
        "}",
        "",
        "- (void)doStuff {",
        "}",
        "@end"
      };
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "src", "Class1.mm"), lines);
    }
    
    void generate_cmakelists_txt(const xtd::string& name, const xtd::string& path) const {
      auto lines = xtd::collections::generic::list<xtd::string> {};
      lines.add("cmake_minimum_required(VERSION 3.20)");
      lines.add("");
      lines.add("# Project");
      lines.add(xtd::string::format("project({} LANGUAGES OBJCXX VERSION 1.0.0)", name));
      auto [headers, sources] = get_objectivecpp_sources(path, path);
      lines.add("set(INCLUDES");
      for (const auto& file : headers)
        lines.add(xtd::string::format("  {}", file));
      lines.add(")");
      lines.add("set(SOURCES");
      for (const auto& file : sources)
        lines.add(xtd::string::format("  {}", file));
      lines.add(")");
      lines.add("source_group(include FILES ${INCLUDES})");
      lines.add("source_group(src FILES ${SOURCES})");
      lines.add(xtd::string::format("add_definitions(-D{0}_EXPORT)", name.to_upper()));
      lines.add("");
      lines.add("# Options");
      lines.add("set_property(GLOBAL PROPERTY USE_FOLDERS ON)");
      lines.add("");
      lines.add("# Application properties");
      lines.add("add_library(${PROJECT_NAME} SHARED ${INCLUDES} ${SOURCES})");
      lines.add("target_include_directories(${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include> $<INSTALL_INTERFACE:include>)");
      lines.add("");
      lines.add("# Install");
      lines.add(xtd::string::format("install(DIRECTORY include/. DESTINATION include/{})", name));
      lines.add(xtd::string::format("file(WRITE ${{CMAKE_CURRENT_BINARY_DIR}}/{}Config.cmake", name));
      lines.add("  \"include(CMakeFindDependencyMacro)\\n\"");
      lines.add("  \"include(\\\"\\${CMAKE_CURRENT_LIST_DIR}/${PROJECT_NAME}.cmake\\\")\\n\"");
      lines.add("  \"\\n\"");
      lines.add(xtd::string::format("  \"get_filename_component({}_INCLUDE_DIRS \\\"\\${{CMAKE_CURRENT_LIST_DIR}}/../include\\\" ABSOLUTE)\\n\"", name.to_upper()));
      lines.add(xtd::string::format("  \"get_filename_component({}_LIBRARIES_DIRS \\\"\\${{CMAKE_CURRENT_LIST_DIR}}/../lib\\\" ABSOLUTE)\\n\"", name.to_upper()));
      lines.add("  \"\\n\"");
      lines.add(xtd::string::format("  \"set({}_LIBRARIES {})\\n\"", name.to_upper(), name));
      lines.add(xtd::string::format("  \"set({}_FOUND TRUE)\\n\"", name.to_upper()));
      lines.add(")");
      lines.add(xtd::string::format("install(FILES ${{CMAKE_CURRENT_BINARY_DIR}}/{}Config.cmake DESTINATION cmake)", name));
      lines.add("install(TARGETS ${PROJECT_NAME} EXPORT ${PROJECT_NAME} DESTINATION lib)");
      lines.add("install(EXPORT ${PROJECT_NAME} DESTINATION cmake)");
      
      xtd::io::file::write_all_lines(xtd::io::path::combine(path, "CMakeLists.txt"), lines);
    }
  };
}

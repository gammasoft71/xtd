#pragma once
#include <map>
#include <xtd/bit_converter>
#include <xtd/environment>
#include <xtd/guid>
#include <xtd/object>
#include <xtd/string>
#include <xtd/io/directory>
#include <xtd/io/file>
#include <xtd/io/path>

namespace xtdc_command {
  class base_project : public xtd::object {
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
    base_project() = delete;
    explicit base_project(const xtd::string& path) : current_path_(path) {}
    
    virtual void create(const xtd::string& name, bool create_solution) const = 0;
    
    const xtd::string& current_path() const noexcept {return current_path_;}
    
  protected:
    static std::tuple<xtd::array<xtd::string>, xtd::array<xtd::string >> get_c_sources(const xtd::string& current_path, const xtd::string& path) {
      xtd::collections::generic::list<xtd::string> headers;
      xtd::collections::generic::list<xtd::string> sources;
      for (const auto& file : xtd::io::directory::get_files(path, "*.h"))
        headers.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.c"))
        sources.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
        
      for (const auto& sub_path : xtd::io::directory::get_directories(path)) {
        auto [sub_headers, sub_sources] = get_c_sources(current_path, sub_path);
        for (const auto& file : sub_headers)
          headers.add(file);
        for (const auto& file : sub_sources)
          sources.add(file);
      }
      
      return std::make_tuple(headers.to_array(), sources.to_array());
    }
    
    static std::tuple<xtd::array<xtd::string>, xtd::array<xtd::string >> get_cpp_sources(const xtd::string& current_path, const xtd::string& path) {
      xtd::collections::generic::list<xtd::string> headers;
      xtd::collections::generic::list<xtd::string> sources;
      for (const auto& file : xtd::io::directory::get_files(path, "*.h"))
        headers.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.hh"))
        headers.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.hpp"))
        headers.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.hxx"))
        headers.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.impl"))
        headers.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.tpp"))
        headers.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.cc"))
        sources.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.cpp"))
        sources.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.cxx"))
        sources.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));

      for (const auto& sub_path : xtd::io::directory::get_directories(path)) {
        auto [sub_headers, sub_sources] = get_cpp_sources(current_path, sub_path);
        for (const auto& file : sub_headers)
          headers.add(file);
        for (const auto& file : sub_sources)
          sources.add(file);
      }
      
      return std::make_tuple(headers.to_array(), sources.to_array());
    }
    
    static std::tuple<xtd::array<xtd::string>, xtd::array<xtd::string>, xtd::array<xtd::string >> get_csharp_sources(const xtd::string& current_path, const xtd::string& path) {
      xtd::collections::generic::list<xtd::string> sources;
      xtd::collections::generic::list<xtd::string> configs;
      xtd::collections::generic::list<xtd::string> xamls;
      for (const auto& file : xtd::io::directory::get_files(path, "*.cs"))
        sources.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.config"))
        configs.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.xaml"))
        xamls.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
        
      for (const auto& sub_path : xtd::io::directory::get_directories(path)) {
        auto [sub_sources, sub_configs, sub_xamls] = get_csharp_sources(current_path, sub_path);
        for (const auto& file : sub_sources)
          sources.add(file);
        for (const auto& file : sub_configs)
          configs.add(file);
        for (const auto& file : sub_xamls)
          xamls.add(file);
      }
      
      return std::make_tuple(sources.to_array(), configs.to_array(), xamls.to_array());
    }
    
    static std::tuple<xtd::array<xtd::string>, xtd::array<xtd::string >> get_objectivec_sources(const xtd::string& current_path, const xtd::string& path) {
      xtd::collections::generic::list<xtd::string> headers;
      xtd::collections::generic::list<xtd::string> sources;
      for (const auto& file : xtd::io::directory::get_files(path, "*.h"))
        headers.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.m"))
        sources.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      
      for (const auto& sub_path : xtd::io::directory::get_directories(path)) {
        auto [sub_headers, sub_sources] = get_objectivec_sources(current_path, sub_path);
        for (const auto& file : sub_headers)
          headers.add(file);
        for (const auto& file : sub_sources)
          sources.add(file);
      }
      
      return std::make_tuple(headers.to_array(), sources.to_array());
    }
    
    static std::tuple<xtd::array<xtd::string>, xtd::array<xtd::string >> get_objectivecpp_sources(const xtd::string& current_path, const xtd::string& path) {
      xtd::collections::generic::list<xtd::string> headers;
      xtd::collections::generic::list<xtd::string> sources;
      for (const auto& file : xtd::io::directory::get_files(path, "*.h"))
        headers.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.hpp"))
        headers.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      for (const auto& file : xtd::io::directory::get_files(path, "*.mm"))
        sources.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      
      for (const auto& sub_path : xtd::io::directory::get_directories(path)) {
        auto [sub_headers, sub_sources] = get_objectivec_sources(current_path, sub_path);
        for (const auto& file : sub_headers)
          headers.add(file);
        for (const auto& file : sub_sources)
          sources.add(file);
      }
      
      return std::make_tuple(headers.to_array(), sources.to_array());
    }

    static xtd::array<xtd::string> get_swift_sources(const xtd::string& current_path, const xtd::string& path) {
      xtd::collections::generic::list<xtd::string> sources;
      for (const auto& file : xtd::io::directory::get_files(path, "*.swift"))
        sources.add(file.replace(current_path + xtd::io::path::directory_separator_char(), xtd::string::empty_string));
      
      for (const auto& sub_path : xtd::io::directory::get_directories(path)) {
        for (const auto& file : get_swift_sources(current_path, sub_path))
          sources.add(file);
      }
      
      return sources.to_array();
    }

  private:
    xtd::string current_path_ = xtd::environment::current_directory();
  };
}

/// @file
/// @brief Contains xtd::expressions::method bind operator.
/// @copyright Copyright (c) 2026 Gammasoft. All rights reserved.
#pragma once
#include "as_expression.hpp"
#include "expression_operand.hpp"
#include "expression_stream.hpp"
#include "invocation_expression.hpp"
#include <utility>

/// @brief The xtd namespace contains all fundamental classes to access Hardware, Os, System, and more.
namespace xtd {
  /// @brief The xtd::expressions namespace provides a lightweight, composable expression template framework for building and evaluating lazy, strongly-typed functional expressions from arbitrary callables
  namespace expressions {
    /// @brief The xtd::expressions::method_type contains the method type.
    /// @par Namespace
    /// xtd::expressions
    /// @par Header
    /// ```cpp
    /// #include <xtd/expressions/method_call_expression>
    /// ```
    /// @par Library
    /// xtd.system
    /// @ingroup xtd_system expressions
    /// @remarks The xtd::expressions::method_type struct is used by xtd::expressions::method.
    template<typename method_t, typename... args_t>
    struct method_type {
      const char* name = nullptr;
      method_t method;
      std::tuple<args_t...> args;
    };
    
    /// @brief The xtd::expressions::method is use to bind object method.
    /// @par Namespace
    /// xtd::expressions
    /// @par Header
    /// ```cpp
    /// #include <xtd/expressions/method_call_expression>
    /// ```
    /// @par Library
    /// xtd.system
    /// @ingroup xtd_system expressions
    /// @remarks The xtd::expressions::method mzthod is used by xtd::expressions::operator ^().
    template<typename method_t, typename... args_t>
    constexpr auto method(method_t method, args_t&&... args) {
      return method_type<method_t, decltype(as_expression(std::forward<args_t>(args)))...>{"<method>", method, std::make_tuple(as_expression(std::forward<args_t>(args))...)};
    }
    /// @brief The xtd::expressions::method is use to bind object method.
    /// @par Namespace
    /// xtd::expressions
    /// @par Header
    /// ```cpp
    /// #include <xtd/expressions/method_call_expression>
    /// ```
    /// @par Library
    /// xtd.system
    /// @ingroup xtd_system expressions
    /// @remarks The xtd::expressions::method mzthod is used by xtd::expressions::operator ^().
    template<typename method_t, typename... args_t>
    constexpr auto method(const char* name, method_t method, args_t&&... args) {
      return method_type<method_t, decltype(as_expression(std::forward<args_t>(args)))...>{name, method, std::make_tuple(as_expression(std::forward<args_t>(args))...)};
    }

    /// @brief The xtd::expressions::as_expression method convert a type as xtd::expressions::expression or xtd::expressions::constant.
    /// @param value The value to convert.
    /// @raturn The result as xtd::expressions::expression or xtd::expressions::constant.
    /// @par Namespace
    /// xtd::expressions
    /// @par Header
    /// ```cpp
    /// #include <xtd/expressions/method_call_expression>
    /// ```
    /// @par Library
    /// xtd.system
    /// @ingroup xtd_system
    /// @remarks The xtd::expressions::as_expression method is used by xtd::expressions operators.
    template<typename expression_t, typename method_t>
    struct method_call_expression : invocation_expression {
      /// @name Public Fields
      
      /// @{
      /// @brief The operator precedence. That contains one of xtd::expressions::operator_precedence values.
      static constexpr operator_precedence precedence = operator_precedence::method_access;
      /// @}
      
      /// @name Public Constructors
      
      /// @{
      /// @brief Initialize a new xtd::expressions::method_call_expression object.
      constexpr method_call_expression() = default;
      
      /// @brief Initialize a new xtd::expressions::method_call_expression object with specified expression and method operands.
      /// @param expression The expression operand.
      /// @param method The method operand.
      constexpr method_call_expression(expression_t expression, method_t method) : expression {std::move(expression)}, method {std::move(method)} {}
      /// @}
      
      /// @name Public Operators
      
      /// @{
      /// @brief Add the specified arguments.
      /// @param args the arguments to add.
      /// @return The result of method.
      template<typename... call_args_t>
      constexpr decltype(auto) operator()(call_args_t&&... call_args) const {
        auto&& obj = expression(std::forward<call_args_t>(call_args)...);
        auto invoke = [&](auto&&... evaluated_args) -> decltype(auto) {
          if constexpr (std::is_pointer_v<std::decay_t<decltype(obj)>>) return (obj->*method.method)(std::forward<decltype(evaluated_args)>(evaluated_args)...);
          else return (obj.*method.method)(std::forward<decltype(evaluated_args)>(evaluated_args)...);
        };
        auto eval_arg = [&](auto&& expr) -> decltype(auto) {return expr(std::forward<call_args_t>(call_args)...);};
        return std::apply([&](auto&&... exprs) -> decltype(auto) {return invoke(eval_arg(exprs)...);}, method.args);
      }
      /// @}
      
      /// @cond
      friend inline auto operator <<(std::ostream& os, const method_call_expression& e) -> std::ostream& {
        os << expression_stream {e.expression, e.precedence} << "." << e.method.name << "(";
        std::apply([&os](auto&&... args) {
          bool first = true;
          ((os << (first ? "" : ", ") << expression_stream {args, operator_precedence::lowest}, first = false), ...);
        }, e.method.args);
        os << ")";
        return os;
      }
      /// @endcond

    private:
      [[no_unique_address]] expression_t expression;
      [[no_unique_address]] method_t method;
    };

    /// @name Public Operators
    
    /// @{
    /// @brief Bind method operator.
    /// @param expression The expression that associate to the  binded method.
    /// @param method The binded mehtod to execute.
    /// @return The result of the binded method.
    /// @par Namespace
    /// xtd::expressions
    /// @par Header
    /// ```cpp
    /// #include <xtd/expressions/method_call_expression>
    /// ```
    /// @par Library
    /// xtd.system
    /// @ingroup xtd_system expressions
    /// @par Examples
    /// The following example demonstrates how to use xtd::expressions::not_equal_to_expression.
    /// ```cpp
    /// #include <xtd/xtd>
    ///
    /// auto main() -> int {
    ///   auto fct1 = _*method(&string::to_upper);
    ///   println("fct1 result => {}", fct1("Hello"_s));
    ///   auto fct2 = _*method(overload<usize, usize>{}(&string::substring), 7, 6);
    ///   println("fct2 result => {}", fct2("Hello, World!"_s));
    ///   auto fct3 = _1*method(overload<usize, usize>{}(&string::substring), _2, _3);
    ///   println("fct3 result => {}", fct3("Hello, World!"_s, 7, 6));
    /// }
    ///
    /// // This code produces the following output :
    /// //
    /// // fct1 result => HELLO
    /// // fct2 result => World!
    /// // fct3 result => World!
    /// ```
    template<typename expression_t, typename method_t, typename... stored_args_t>
    requires expression_operand<expression_t> || expression_operand<method_type<method_t, stored_args_t...>>
    constexpr auto operator*(expression_t expression, method_type<method_t, stored_args_t...> method) {
      auto expr = as_expression(expression);
      return method_call_expression<std::decay_t<decltype(expr)>, method_type<method_t, stored_args_t...>> {std::move(expr), std::move(method)};
    }
    
    /// @brief Bind method alternative operator.
    /// @param expression The expression that associate to the  binded method.
    /// @param method The binded mehtod to execute.
    /// @return The result of the binded method.
    /// @par Namespace
    /// xtd::expressions
    /// @par Header
    /// ```cpp
    /// #include <xtd/expressions/method_call_expression>
    /// ```
    /// @par Library
    /// xtd.system
    /// @ingroup xtd_system expressions
    /// @par Examples
    /// The following example demonstrates how to use xtd::expressions::not_equal_to_expression.
    /// ```cpp
    /// #include <xtd/xtd>
    ///
    /// auto main() -> int {
    ///   auto fct1 = _ | method(&string::to_upper);
    ///   println("fct1 result => {}", fct1("Hello"_s));
    ///   auto fct2 = _ | method(overload<usize, usize>{}(&string::substring), 7, 6);
    ///   println("fct2 result => {}", fct2("Hello, World!"_s));
    ///   auto fct3 = _1 | method(overload<usize, usize>{}(&string::substring), _2, _3);
    ///   println("fct3 result => {}", fct3("Hello, World!"_s, 7, 6));
    /// }
    ///
    /// // This code produces the following output :
    /// //
    /// // fct1 result => HELLO
    /// // fct2 result => World!
    /// // fct3 result => World!
    /// ```
    template<typename expression_t, typename method_t, typename... stored_args_t>
    requires expression_operand<expression_t> || expression_operand<method_type<method_t, stored_args_t...>>
    constexpr auto operator |(expression_t expression, method_type<method_t, stored_args_t...> method) {
      return std::forward<expression_t>(expression) * std::forward<method_type<method_t, stored_args_t...>>(method);
    }
    /// @}
  }
}

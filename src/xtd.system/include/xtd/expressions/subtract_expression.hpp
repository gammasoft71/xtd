/// @file
/// @brief Contains xtd::expressions::subtract_expression operator.
/// @copyright Copyright (c) 2026 Gammasoft. All rights reserved.
#pragma once
#include "as_expression.hpp"
#include "binary_expression.hpp"
#include "expression_operand.hpp"
#include "expression_stream.hpp"
#include <utility>

/// @brief The xtd namespace contains all fundamental classes to access Hardware, Os, System, and more.
namespace xtd {
  /// @brief The xtd::expressions namespace provides a lightweight, composable expression template framework for building and evaluating lazy, strongly-typed functional expressions from arbitrary callables
  namespace expressions {
    /// @brief The xtd::expressions::subtract_expression is the subtract expression.
    /// @par Namespace
    /// xtd::expressions
    /// @par Header
    /// ```cpp
    /// #include <xtd/expressions/subtract_expression>
    /// ```
    /// @par Library
    /// xtd.system
    /// @ingroup xtd_system
    /// @remarks The xtd::expressions::subtract_expression struct is used by xtd::expressions::expression::subtract expression.
    template<typename left_t, typename right_t>
    struct subtract_expression : binary_expression {
      /// @name Public Fields
      
      /// @{
      /// @brief The operator precedence. That contains one of xtd::expressions::operator_precedence values.
      static constexpr operator_precedence precedence = operator_precedence::subtraction;
      /// @}

      /// @name Public Constructors
      
      /// @{
      /// @brief Initialize a new xtd::expressions::subtract_expression object.
      constexpr subtract_expression() = default;
      
      /// @brief Initialize a new xtd::expressions::subtract_expression object with specified left and right operands.
      /// @param left The left operand.
      /// @param right The right operand.
      constexpr subtract_expression(left_t left, right_t right) : left {std::move(left)}, right {std::move(right)} {}
      /// @}
      
      /// @name Public Operators
      
      /// @{
      /// @brief Subtract the specified arguments.
      /// @param args the arguments to subtract.
      /// @return The result of subtract.
      template<typename... args_t>
      constexpr auto operator()(args_t&&... args) const {return left(std::forward<args_t>(args)...) - right(std::forward<args_t>(args)...);}
      /// @}
      
      /// @cond
      friend inline auto operator <<(std::ostream& os, const subtract_expression& e) -> std::ostream& {return os << expression_stream {e.left, e.precedence} << " - " << expression_stream {e.right, e.precedence};}
      /// @endcond

    private:
      [[no_unique_address]] left_t left;
      [[no_unique_address]] right_t right;
    };
    
    /// @cond
    template<typename left_t, typename right_t>
    requires std::is_base_of_v<expression, std::decay_t<left_t>> || std::is_base_of_v<expression, std::decay_t<right_t>>
    constexpr auto expression::subtract(left_t left, right_t right) {
      auto left_expression = as_expression(left);
      auto right_expression = as_expression(right);
      return subtract_expression<std::decay_t<decltype(left_expression)>, std::decay_t<decltype(right_expression)>> {std::move(left_expression), std::move(right_expression)};
    }
    /// @endcond

    /// @name Public Operators
    
    /// @{
    /// @brief Subtract the specified left and right operands.
    /// @param left The left operand.
    /// @param right The right operand.
    /// @return The result of subtract.
    /// @par Namespace
    /// xtd::expressions
    /// @par Header
    /// ```cpp
    /// #include <xtd/expressions/subtract_expression>
    /// ```
    /// @par Library
    /// xtd.system
    /// @ingroup xtd_system expressions
    /// @par Examples
    /// The following example demonstrates how to use xtd::expressions::expression::subtract.
    /// ```cpp
    /// #include <xtd/xtd>
    ///
    /// auto main() -> int {
    ///   // auto subtract1 = [](auto&& _) {return _ - 10;};
    ///   auto subtract1 = _ - 10;
    ///   println("subtract1 result => {}", subtract1(40));
    ///   auto subtract2 = expression::subtract(_, 10);
    ///   println("subtract2 result => {}", subtract2(40));
    ///   println();
    ///   // auto subtract3 = [](auto&& _1, auto&& _2) {return _1 - _2;};
    ///   auto subtract3 = _1 - _2;
    ///   println("subtract3 result => {}", subtract3(40, 20));
    ///   auto subtract4 = expression::subtract(_1, _2);
    ///   println("subtract4 result => {}", subtract4(40, 20));
    /// }
    ///
    /// // This code produces the following output :
    /// //
    /// // subtract1 result => 30
    /// // subtract2 result => 30
    /// //
    /// // subtract3 result => 20
    /// // subtract4 result => 20
    /// ```
    template<typename left_t, typename right_t>
    requires expression_operand<left_t> || expression_operand<right_t>
    constexpr auto operator -(left_t left, right_t right) {return expression::subtract(std::move(left), std::move(right));}
    /// @}
  }
}

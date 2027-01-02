/// @file
/// @brief Contains xtd::expressions::compare_three_way operator.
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
    /// @brief The xtd::expressions::compare_three_way is the three_way_comparison expression.
    /// @par Namespace
    /// xtd::expressions
    /// @par Header
    /// ```cpp
    /// #include <xtd/expressions/compare_three_way>
    /// ```
    /// @par Library
    /// xtd.system
    /// @ingroup xtd_system
    /// @par Examples
    /// The following example demonstrates how to use xtd::expressions::compare_three_way.
    /// ```cpp
    /// #include <xtd/xtd>
    ///
    /// auto main() -> int {
    ///   // auto compare_three_way1 = [value](auto&& _) {return _ <=> 10;};
    ///   auto compare_three_way1 = _ <=> 10;
    ///   println("compare_three_way1 result => {}", compare_three_way1(42));
    ///   auto compare_three_way2 =  expression::compare_three_way(_, 10);
    ///   println("compare_three_way2 result => {}", compare_three_way2(42));
    ///   println();
    ///   //auto compare_three_way3 = [](auto&& _1, auto&& _2) {return _1 <=> _2;};
    ///   auto compare_three_way3 = _1 <=> _2;
    ///   println("compare_three_way3 result => {}", compare_three_way3(42, 42));
    ///   auto compare_three_way4 =  expression::compare_three_way(_1, _2);
    ///   println("compare_three_way4 result => {}", compare_three_way4(42, 42));
    /// }
    ///
    /// // This code produces the following output :
    /// //
    /// // three_way_comparison1 result => greater
    /// // three_way_comparison2 result => equivalent
    /// ```
    /// @remarks The xtd::expressions::compare_three_way struct is used by xtd::expressions::expression::compare_three_way expression.
    template<typename left_t, typename right_t>
    struct compare_three_way : binary_expression {
      /// @name Public Fields
      
      /// @{
      /// @brief The operator precedence. That contains one of xtd::expressions::operator_precedence values.
      static constexpr operator_precedence precedence = operator_precedence::three_way_comparison;
      /// @}
      
      /// @name Public Constructors
      
      /// @{
      /// @brief Initialize a new xtd::expressions::compare_three_way object.
      constexpr compare_three_way() = default;
      
      /// @brief Initialize a new xtd::expressions::compare_three_way object with specified left and right operands.
      /// @param left The left operand.
      /// @param right The right operand.
      constexpr compare_three_way(left_t left, right_t right) : left {std::move(left)}, right {std::move(right)} {}
      /// @}
      
      /// @name Public Operators
      
      /// @{
      /// @brief Equal to the specified arguments.
      /// @param args the arguments to three_way_comparison.
      /// @return The result of three_way_comparison.
      template<typename... args_t>
      constexpr auto operator()(args_t&&... args) const {return left(std::forward<args_t>(args)...) <=> right(std::forward<args_t>(args)...);}
      /// @}
      
      /// @cond
      friend inline auto operator <<(std::ostream& os, const compare_three_way& e) -> std::ostream& {return os << expression_stream {e.left, e.precedence} << " <=> " << expression_stream {e.right, e.precedence};}
      /// @endcond

    private:
      [[no_unique_address]] left_t left;
      [[no_unique_address]] right_t right;
    };
    
    /// @cond
    template<typename left_t, typename right_t>
    requires std::is_base_of_v<expression, std::decay_t<left_t>> || std::is_base_of_v<expression, std::decay_t<right_t>>
    constexpr auto expression::compare_three_way(left_t left, right_t right) {
      auto left_expression = as_expression(left);
      auto right_expression = as_expression(right);
      return expressions::compare_three_way<std::decay_t<decltype(left_expression)>, std::decay_t<decltype(right_expression)>> {std::move(left_expression), std::move(right_expression)};
    }

    template<typename left_t, typename right_t>
    requires std::is_base_of_v<expression, std::decay_t<left_t>> || std::is_base_of_v<expression, std::decay_t<right_t>>
    constexpr auto expression::spaceship(left_t left, right_t right) {return expression::compare_three_way(std::move(left), std::move(right));}
    /// @endcond

    /// @name Public Operators
    
    /// @{
    /// @brief Equal to the specified left and right operands.
    /// @param left The left operand.
    /// @param right The right operand.
    /// @return The result of compare three way.
    /// @par Namespace
    /// xtd::expressions
    /// @par Header
    /// ```cpp
    /// #include <xtd/expressions/compare_three_way>
    /// ```
    /// @par Library
    /// xtd.system
    /// @ingroup xtd_system expressions
    /// @par Examples
    /// The following example demonstrates how to use xtd::expressions::compare_three_way.
    /// ```cpp
    /// #include <xtd/xtd>
    ///
    /// auto main() -> int {
    ///   // auto compare_three_way1 = [value](auto&& _) {return _ <=> 10;};
    ///   auto compare_three_way1 = _ <=> 10;
    ///   println("compare_three_way1 result => {}", compare_three_way1(42));
    ///   auto compare_three_way2 =  expression::compare_three_way(_, 10);
    ///   println("compare_three_way2 result => {}", compare_three_way2(42));
    ///   println();
    ///   //auto compare_three_way3 = [](auto&& _1, auto&& _2) {return _1 <=> _2;};
    ///   auto compare_three_way3 = _1 <=> _2;
    ///   println("compare_three_way3 result => {}", compare_three_way3(42, 42));
    ///   auto compare_three_way4 =  expression::compare_three_way(_1, _2);
    ///   println("compare_three_way4 result => {}", compare_three_way4(42, 42));
    /// }
    ///
    /// // This code produces the following output :
    /// //
    /// // three_way_comparison1 result => greater
    /// // three_way_comparison2 result => equivalent
    /// ```
    template<typename left_t, typename right_t>
    requires expression_operand<left_t> || expression_operand<right_t>
    constexpr auto operator <=>(left_t left, right_t right) {return expression::compare_three_way(std::move(left), std::move(right));}
    /// @}
  }
}

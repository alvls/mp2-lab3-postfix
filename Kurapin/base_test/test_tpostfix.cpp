#include <gtest.h>
#include "postfix.h"

//#include "gtest/gtest_prod.h"

TEST(TPostfix, can_create_postfix)
{
  ASSERT_NO_THROW(TPostfix p);
}
TEST(TPostfix, can_create_postfix_with_infix) {
	ASSERT_NO_THROW(TPostfix p("a + b"));
}
TEST(TPostfix, can_get_infix) {
	TPostfix p("a + b");

	ASSERT_EQ(p.GetInfix(), "a + b");
}
TEST(TPostfix, can_set_infix) {
	TPostfix p("a + b");

	ASSERT_NO_THROW(p.SetInfix("a * b"));
	ASSERT_EQ(p.GetInfix(), "a * b");
}
TEST(TPostfix, can_tokenize) {
	TPostfix p("a + b");

	ASSERT_NO_THROW(p.Tokenize(p.GetInfix()));

}
TEST(TPostfix, can_get_tokenization) {
	TPostfix p("a + b");

	ASSERT_NO_THROW(p.GetTokenization());
}
TEST(TPostfix, can_postfix) {
	TPostfix p("a + b");

	ASSERT_NO_THROW(p.ToPostfix());
	const std::vector<std::string> expected = { "a", "b", "+" };
	EXPECT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, can_get_postfix) {
	TPostfix p("a + b");

	p.ToPostfix();
	ASSERT_NO_THROW(p.GetPostfix());
}
TEST(TPostfix, can_calculate) {
	TPostfix p("1 + 2");

	ASSERT_NO_THROW(p.Calculate());
	EXPECT_EQ(p.Calculate(), 3);
}
TEST(TPostfix, is_number_prevents_first_point) {
	TPostfix p;

	ASSERT_FALSE(p.IsNumber(".85"));
}
TEST(TPostfix, is_number_can_have_only_one_point) {
	TPostfix p;

	ASSERT_FALSE(p.IsNumber("6.85.7"));
}
TEST(TPostfix, is_number_prevents_letters) {
	TPostfix p;

	ASSERT_FALSE(p.IsNumber("0.7j8"));
}
TEST(TPostfix, is_var_starts_with_letter) {
	TPostfix p;

	ASSERT_FALSE(p.IsVar("5a"));
	ASSERT_TRUE(p.IsVar("A5"));
}
TEST(TPostfix, is_var_prevents_punctuation) {
	TPostfix p;

	ASSERT_FALSE(p.IsVar("fb:y"));
}
TEST(TPostfix, NEGATE_is_not_variable) {
	TPostfix p;

	ASSERT_FALSE(p.IsVar("NEGATE"));
}
TEST(TPostfix, spaces_acts_as_delimiters_in_tokenization) {
	TPostfix p("11 + 2");

	std::vector<std::string> expected = { "11", "+", "2" };
	std::vector<std::string> result = p.Tokenize(p.GetInfix());

	ASSERT_EQ(result.size(), 3);
	ASSERT_EQ(result[0], expected[0]);
	ASSERT_EQ(result[1], expected[1]);
	ASSERT_EQ(result[2], expected[2]);
}
TEST(TPostfix, unusual_symbols_during_tokenization_are_skipped) {
	TPostfix p("11 : = $ < `");

	std::vector<std::string> expected = { "11" };
	std::vector<std::string> result = p.Tokenize(p.GetInfix());

	ASSERT_EQ(result.size(), 1);
}
TEST(TPostfix, unary_and_binary_minus_are_different_during_tokenization) {
	TPostfix p("-11 - 2");

	std::vector<std::string> expected = { "NEGATE", "11", "-", "2" };
	std::vector<std::string> result = p.Tokenize(p.GetInfix());

	ASSERT_EQ(result.size(), 4);
	ASSERT_EQ(result[0], expected[0]);
	ASSERT_EQ(result[1], expected[1]);
	ASSERT_EQ(result[2], expected[2]);
	ASSERT_EQ(result[3], expected[3]);
}
TEST(TPostfix, all_expected_symbols_are_tokenized) {
	TPostfix p("-1.1 + 2 * ab - (a7 / 3)");

	std::vector<std::string> expected = { "NEGATE", "1.1", "+", "2", "*", "ab", "-", "(", "a7", "/", "3", ")"};
	std::vector<std::string> result = p.Tokenize(p.GetInfix());

	ASSERT_EQ(result.size(), 12);
	ASSERT_EQ(result[0], expected[0]);
	ASSERT_EQ(result[1], expected[1]);
	ASSERT_EQ(result[2], expected[2]);
	ASSERT_EQ(result[3], expected[3]);
	ASSERT_EQ(result[4], expected[4]);
	ASSERT_EQ(result[5], expected[5]);
	ASSERT_EQ(result[6], expected[6]);
	ASSERT_EQ(result[7], expected[7]);
	ASSERT_EQ(result[8], expected[8]);
	ASSERT_EQ(result[9], expected[9]);
	ASSERT_EQ(result[10], expected[10]);
	ASSERT_EQ(result[11], expected[11]);
}
TEST(TPostfix, empty_infix_returns_empty_postfix) {
	TPostfix p("");

	std::vector<std::string> expected;
	ASSERT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, can_get_base_operations_postfix) {
	TPostfix p("a + b");
	std::vector<std::string> expected = { "a", "b", "+" };
	ASSERT_NO_THROW(p.ToPostfix());
	ASSERT_EQ(p.ToPostfix(), expected);

	p.SetInfix("a - b");
	expected = { "a", "b", "-" };
	ASSERT_NO_THROW(p.ToPostfix());
	ASSERT_EQ(p.ToPostfix(), expected);

	p.SetInfix("a * b");
	expected = { "a", "b", "*" };
	ASSERT_NO_THROW(p.ToPostfix());
	ASSERT_EQ(p.ToPostfix(), expected);

	p.SetInfix("a / b");
	expected = { "a", "b", "/" };
	ASSERT_NO_THROW(p.ToPostfix());
	ASSERT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, var_order_is_left_to_right_postfix) {
	TPostfix p("a - b");
	std::vector<std::string> expected = { "a", "b", "-" };
	ASSERT_EQ(p.ToPostfix(), expected);

	p.SetInfix("b - a");
	expected = { "b", "a", "-" };
	ASSERT_EQ(p.ToPostfix(), expected);

	p.SetInfix("a / b");
	expected = { "a", "b", "/" };
	ASSERT_EQ(p.ToPostfix(), expected);

	p.SetInfix("b / a");
	expected = { "b", "a", "/" };
	ASSERT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, operation_priority_changes_postfix) {
	TPostfix p("a + b * c");
	std::vector<std::string> expected = { "a", "b", "c", "*", "+"};
	ASSERT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, can_round_brackets_postfix) {
	TPostfix p("(a + b)");
	std::vector<std::string> expected = { "a", "b", "+" };
	ASSERT_NO_THROW(p.ToPostfix());
	ASSERT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, round_brackets_change_priorities_postfix) {
	TPostfix p("(a + b) * c");
	std::vector<std::string> expected = { "a", "b", "+", "c", "*" };
	ASSERT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, opening_round_bracket_throws_without_closing_bracket_postfix) {
	TPostfix p("(a + b");
	ASSERT_ANY_THROW(p.ToPostfix());
}
TEST(TPostfix, closing_round_bracket_throws_without_opening_bracket_postfix) {
	TPostfix p("a + b)");
	ASSERT_ANY_THROW(p.ToPostfix());
}
TEST(TPostfix, round_brackets_empty_contents_do_nothing_postfix) {
	TPostfix p("() + 3");
	std::vector<std::string> expected = { "3", "+"};
	ASSERT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, can_nest_round_brackets_postfix) {
	TPostfix p("d * ((a + b) * c)");
	std::vector<std::string> expected = { "d", "a", "b", "+", "c", "*", "*"};
	ASSERT_NO_THROW(p.ToPostfix());
	ASSERT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, can_negate_postfix) {
	TPostfix p("-a");
	std::vector<std::string> expected = { "a", "NEGATE"};
	ASSERT_NO_THROW(p.ToPostfix());
	ASSERT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, can_double_negate_postfix) {
	TPostfix p("--a");
	std::vector<std::string> expected = { "a", "NEGATE", "NEGATE" };
	ASSERT_NO_THROW(p.ToPostfix());
	ASSERT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, can_multi_negate_postfix) {
	TPostfix p("----a");
	std::vector<std::string> expected = { "a", "NEGATE", "NEGATE", "NEGATE", "NEGATE" };
	ASSERT_NO_THROW(p.ToPostfix());
	ASSERT_EQ(p.ToPostfix(), expected);
}
TEST(TPostfix, can_calculate_base_operations) {
	TPostfix p("10 + 5");
	ASSERT_NO_THROW(p.Calculate());
	ASSERT_EQ(p.Calculate(), 15.0);

	p.SetInfix("10 - 5");
	ASSERT_NO_THROW(p.Calculate());
	ASSERT_EQ(p.Calculate(), 5.0);

	p.SetInfix("10 * 5");
	ASSERT_NO_THROW(p.Calculate());
	ASSERT_EQ(p.Calculate(), 50.0);

	p.SetInfix("10 / 5");
	ASSERT_NO_THROW(p.Calculate());
	ASSERT_EQ(p.Calculate(), 2.0);
}
TEST(TPostfix, round_brackets_change_priority_calculation) {
	TPostfix p("(10 + 5) * 4");
	ASSERT_EQ(p.Calculate(), 60.0);
}
TEST(TPostfix, can_nest_round_brackets_calculation) {
	TPostfix p("(20 - (10 + 5)) * 4");
	ASSERT_EQ(p.Calculate(), 20.0);
}
TEST(TPostfix, empty_postfix_returns_0) {
	TPostfix p("");
	ASSERT_EQ(p.Calculate(), 0.0);
}
TEST(TPostfix, number_without_operation_returns_input) {
	TPostfix p("5");
	ASSERT_EQ(p.Calculate(), 5.0);
}
TEST(TPostfix, not_enough_numbers_for_unary_throws) {
	TPostfix p("-");
	ASSERT_ANY_THROW(p.Calculate());
}
TEST(TPostfix, not_enough_numbers_for_binary_throws) {
	TPostfix p("5 - ");
	ASSERT_ANY_THROW(p.Calculate());

	p.SetInfix("5 + ");
	ASSERT_ANY_THROW(p.Calculate());

	p.SetInfix("5 * ");
	ASSERT_ANY_THROW(p.Calculate());

	p.SetInfix("5 / ");
	ASSERT_ANY_THROW(p.Calculate());
}
TEST(TPostfix, excess_tokens_after_calculation_throws) {
	TPostfix p("5 55");
	ASSERT_ANY_THROW(p.Calculate());
	p.SetInfix("b a5");
	ASSERT_ANY_THROW(p.Calculate());
}
//TEST(TPostfix, no_tokens_after_calculation_throws) { оно вроде вообще не может вылезти никогда
//
//}
TEST(TPostfix, zero_division_throws) {
	TPostfix p("5 / 0");
	ASSERT_ANY_THROW(p.Calculate());
}
TEST(TPostfix, can_negate_calculation) {
	TPostfix p("-(5 + 4)");
	ASSERT_NO_THROW(p.Calculate());
	ASSERT_EQ(p.Calculate(), -9.0);
}
TEST(TPostfix, can_multi_negate_calculation) {
	TPostfix p("----(5 + 4)");
	ASSERT_NO_THROW(p.Calculate());
	ASSERT_EQ(p.Calculate(), 9.0);
}


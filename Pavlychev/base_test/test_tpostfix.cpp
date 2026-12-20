#include "postfix.h"
#include <gtest.h>

TEST(TPostfix, can_create_postfix)
{
  ASSERT_NO_THROW(TPostfix p);
}

TEST(TPostfix, can_get_infix)
{
  TPostfix p("a + b");
  EXPECT_EQ("a + b", p.GetInfix());
}

TEST(TPostfix, can_convert_simple_expression_to_postfix)
{
  TPostfix p("a + b");
  p.ToPostfix();
  EXPECT_EQ("ab+", p.GetPostfix());
}

TEST(TPostfix, can_convert_expression_with_multiplication_to_postfix)
{
  TPostfix p("a + b * c");
  p.ToPostfix();
  // Постфиксная форма должна быть abc*+ (сначала умножение, потом сложение)
  EXPECT_EQ("abc*+", p.GetPostfix());
}

TEST(TPostfix, can_calculate_simple_expression)
{
  TPostfix p("a + b");
  p.ToPostfix();
  p.SetVariable('a', 2);
  p.SetVariable('b', 3);
  EXPECT_DOUBLE_EQ(5.0, p.Calculate());
}

TEST(TPostfix, can_calculate_expression_with_multiplication)
{
  TPostfix p("a + b * c");
  p.ToPostfix();
  p.SetVariable('a', 2);
  p.SetVariable('b', 3);
  p.SetVariable('c', 4);
  // 2 + 3 * 4 = 14
  EXPECT_DOUBLE_EQ(14.0, p.Calculate());
}

TEST(TPostfix, can_calculate_expression_with_parentheses)
{
  TPostfix p("(a + b) * c");
  p.ToPostfix();
  p.SetVariable('a', 2);
  p.SetVariable('b', 3);
  p.SetVariable('c', 4);
  // (2 + 3) * 4 = 20
  EXPECT_DOUBLE_EQ(20.0, p.Calculate());
}

TEST(TPostfix, throws_when_divide_by_zero)
{
  TPostfix p("a / b");
  p.ToPostfix();
  p.SetVariable('a', 10);
  p.SetVariable('b', 0);
  ASSERT_ANY_THROW(p.Calculate());
}
#include "stack.h"
#include <gtest.h>

TEST(TStack, can_create_stack_with_positive_length)
{
  ASSERT_NO_THROW(TStack<int> st(5));
}
TEST(TStack, cant_create_invalid_size_stack) {
	ASSERT_ANY_THROW(TStack<int> st(0));
	ASSERT_ANY_THROW(TStack<int> st(101));
}
TEST(TStack, can_create_copy_constructor_stack) {
	TStack<int> st(2);

	ASSERT_NO_THROW(TStack<int> st2(st));
}
TEST(TStack, copy_constructor_stack_has_its_own_memory) {
	TStack<int> st(2);

	TStack<int> st2(st);
	st.Push(5);

	ASSERT_TRUE(st2.Empty());
}
TEST(TStack, can_copy_assign_stack) {
	TStack<int> st(2);

	ASSERT_NO_THROW(TStack<int> st2 = st);
}
TEST(TStack, copy_assign_stack_has_its_own_memory) {
	TStack<int> st(2);

	TStack<int> st2 = st;
	st.Push(5);

	ASSERT_TRUE(st2.Empty());
}
TEST(TStack, can_push_in_stack) {
	TStack<int> st(2);

	ASSERT_NO_THROW(st.Push(5));
}
TEST(TStack, can_pop_from_stack) {
	TStack<int> st(2);
	st.Push(5);

	ASSERT_NO_THROW(st.Pop());
}
TEST(TStack, can_get_stack_top) {
	TStack<int> st(2);
	st.Push(5);

	ASSERT_NO_THROW(st.Top());
}
TEST(TStack, push_actually_adds_element) {
	TStack<int> st(2);
	st.Push(5);

	ASSERT_FALSE(st.Empty());
}
TEST(TStack, pop_actually_deletes_element) {
	TStack<int> st(2);
	st.Push(5);
	st.Pop();

	ASSERT_TRUE(st.Empty());
}
TEST(TStack, pop_returns_what_was_pushed) {
	TStack<int> st(2);
	st.Push(5);

	ASSERT_EQ(st.Pop(), 5);
}
TEST(TStack, can_clear_stack) {
	TStack<int> st(2);
	st.Push(5);

	ASSERT_NO_THROW(st.Clear());
	EXPECT_TRUE(st.Empty());
}
TEST(TStack, empty_and_full_work) {
	TStack<int> st(2);
	EXPECT_TRUE(st.Empty());
	EXPECT_FALSE(st.Full());

	st.Push(10);
	EXPECT_FALSE(st.Empty());
	EXPECT_FALSE(st.Full());

	st.Push(20);
	EXPECT_FALSE(st.Empty());
	EXPECT_TRUE(st.Full());
}
TEST(TStack, cant_pop_from_empty) {
	TStack<int> st(2);
	ASSERT_ANY_THROW(st.Pop());
}
TEST(TStack, cant_get_top_of_empty) {
	TStack<int> st(2);
	ASSERT_ANY_THROW(st.Top());
}
TEST(TStack, push_pop_change_size_correctly) {
	TStack<int> st(2);
	EXPECT_EQ(st.Count(), 0);

	st.Push(10);
	ASSERT_EQ(st.Count(), 1);

	st.Pop();
	ASSERT_EQ(st.Count(), 0);
}
TEST(TStack, cant_push_over_maximum) {
	TStack<int> st(2);
	st.Push(10);
	st.Push(10);
	ASSERT_ANY_THROW(st.Push(10));
}
TEST(TStack, can_push_string) {
	TStack<std::string> st(2);
	ASSERT_NO_THROW(st.Push("ae"));
}
TEST(TStack, can_push_vector) {
	TStack<std::vector<int>> st(2);
	ASSERT_NO_THROW(st.Push({ 1, 2, 3 }));
}

#include <gtest/gtest.h>
#include "stack.h"

using namespace std;

TEST(StackTest, ConstructorAndEmpty) {
    Stack<int> s;
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.getSize(), 0);
}

TEST(StackTest, PushAndTop) {
    Stack<int> s;
    s.push(1);
    EXPECT_FALSE(s.empty());
    EXPECT_EQ(s.getSize(), 1);
    EXPECT_EQ(s.top(), 1);
    
    s.push(2);
    s.push(3);
    EXPECT_EQ(s.getSize(), 3);
    EXPECT_EQ(s.top(), 3);
}

TEST(StackTest, Pop) {
    Stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    EXPECT_EQ(s.top(), 3);
    s.pop();
    EXPECT_EQ(s.getSize(), 2);
    EXPECT_EQ(s.top(), 2);

    s.pop();
    EXPECT_EQ(s.getSize(), 1);
    EXPECT_EQ(s.top(), 1);

    s.pop();
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, Exceptions) {
    Stack<int> s;
    EXPECT_THROW(s.pop(), underflow_error);
    EXPECT_THROW(s.top(), underflow_error);
}


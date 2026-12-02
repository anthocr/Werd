/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

// Tests whether correct guesses are accepted
TEST(WerdTest, correct_guess) {
  Werd game("Secret");
  ASSERT_EQ( true, game.guess("Secret") );
}

//Tests whether guesses increment when limit has been reached
TEST(WerdTest, guess_limit_reached) {
	Werd game("S");
	game.guess("1"); //guess should increase by 1
	unsigned int before = game.guesses();
	game.guess("2"); //guess should stay the same
	unsigned int after = game.guesses();
	ASSERT_EQ(before, after);
}

// Tests whether distance() returns the length of the secret word
TEST(WerdTest, different_lengths) {
	Werd game("Secret");
	unsigned int actual = game.distance("Secrets");
	ASSERT_EQ(actual, 6);
}

// Tests whether distance() counts the differing characters between guess and secret
TEST(WerdTest, different_characters) {
	Werd game("carp");
	unsigned int actual = game.distance("tarp");
	ASSERT_EQ(actual, 1);
}

// Tests whether guesses are case-sensitive
TEST(WerdTest, case_sensitivity) {
	Werd game("SECRET");
	unsigned int actual = game.guess("secret");
	ASSERT_EQ(actual, false);
}

// Tests whether wrong guesses are rejected
TEST(WerdTest, wrong_guess) {
	Werd game("Secret");
	ASSERT_EQ(false, game.guess("Puzzle"));
}

// Tests whether guesses are being counted
TEST(WerdTest, counting_guesses) {
	Werd game("Secret");
	game.guess("puzzle");
	ASSERT_EQ(game.guesses(), 1);
}
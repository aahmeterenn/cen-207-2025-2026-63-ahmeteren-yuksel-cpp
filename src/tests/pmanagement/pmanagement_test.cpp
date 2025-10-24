//#define ENABLE_pmanagement_TEST  // Uncomment this line to enable the pmanagement tests

#include "gtest/gtest.h"
#include "../../pmanagement/header/pmanagement.h"  // Adjust this include path based on your project structure


class pmanagementTest : public ::testing::Test {
protected:
	void SetUp() override {
		// Setup test data
	}

	void TearDown() override {
		// Clean up test data
	}
};

TEST_F(pmanagementTest, ToplamaTest) {
	double result = toplama(5,3);
	EXPECT_DOUBLE_EQ(result, 8.0);
}

TEST_F(pmanagementTest, ToplamaTestFailed) {
	double result = toplama(5, 3);
	EXPECT_DOUBLE_EQ(result, 9.0);
}

/**
 * @brief The main function of the test program.
 *
 * @param argc The number of command-line arguments.
 * @param argv An array of command-line argument strings.
 * @return int The exit status of the program.
 */
int main(int argc, char** argv) {
#ifdef ENABLE_pmanagement_TEST
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
#else
	return 0;
#endif
}
#ifndef AWG_TEST_CHECK_H
#define AWG_TEST_CHECK_H

#include <stdio.h>

static unsigned int awg_test_checks;
static unsigned int awg_test_failures;

#define CHECK(name, condition)                                                \
	do {                                                                   \
		awg_test_checks++;                                               \
		if (condition)                                                   \
			printf("PASS: %s\n", (name));                             \
		else {                                                           \
			fprintf(stderr, "FAIL: %s\n", (name));                   \
			awg_test_failures++;                                       \
		}                                                              \
	} while (0)

static int
test_finish (void)
{
	printf("%u checks, %u failures\n", awg_test_checks, awg_test_failures);
	return awg_test_failures ? 1 : 0;
}

#endif

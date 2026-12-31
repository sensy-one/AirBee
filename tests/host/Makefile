CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -I. -I../../src/zigbee

.PHONY: test clean

test: test_airbee_rejoin
	./test_airbee_rejoin

test_airbee_rejoin: test_airbee_rejoin.c ../../src/zigbee/airbee_rejoin.c \
		../../src/zigbee/airbee_rejoin.h sl_zigbee_types_stub.h
	$(CC) $(CFLAGS) -DAIRBEE_HOST_TEST \
		test_airbee_rejoin.c ../../src/zigbee/airbee_rejoin.c \
		-o test_airbee_rejoin

clean:
	rm -f test_airbee_rejoin

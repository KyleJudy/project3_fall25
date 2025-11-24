#!/bin/bash

# Requires `parallel`, because I'm lazy.

make -s

cp rsh test_cases/
cd test_cases/

printf "%02d\n" {1..10} | \
   parallel -n 1 \
  './rsh < test{}.in 2>/dev/null > /tmp/test{}.out && \
   diff /tmp/test{}.out test{}.out || echo "Test {} ^^^ Failed"'

find ./ -mindepth 1 -maxdepth 1 | grep -v '^./test' | parallel 'rm -r {}'

cd ..

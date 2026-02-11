#!/bin/bash
# writer.sh
for i in {1..10}; do
  echo "SET key$i value$i" | sudo tee /proc/kvstore
  sleep 1
done
#!/bin/bash
# reader.sh
for i in {1..10}; do
  echo "GET key$i" | sudo tee /proc/kvstore
  sleep 1
done
#!/bin/bash
# writer.sh

for i in {1..10}; do
  echo "DEL key$i" | sudo tee /proc/kvstore
  sleep 1
done
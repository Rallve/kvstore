#!/bin/bash
# writer_three.sh
for i in {1..10}; do
  echo "SET sigmakey$i gigavalue$i" | sudo tee /proc/kvstore
  sleep 1
done
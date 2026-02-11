#!/bin/bash
# writer_two.sh
for i in {1..10}; do
  echo "SET nyckel$i värde$i" | sudo tee /proc/kvstore
  sleep 1
done
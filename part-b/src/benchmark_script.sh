#!/bin/bash

##
# @file benchmark_script.sh
# @brief A script to run Redis benchmarks with varying configurations.
# 
# This script checks if the `redis-benchmark` tool is installed, creates a directory
# for storing benchmark results, and runs benchmarks with different numbers of requests
# and connections. The results are saved in the `result/` directory.
#

##
# @brief Check if the Redis benchmark tool is installed.
# If the tool is not found, the script exits with an error message.
if ! command -v redis-benchmark &> /dev/null
then
    echo "redis-benchmark tool is required but not found."
    exit 1
fi

##
# @brief Create a directory to store benchmark results.
# The directory is named `result` and will be created if it does not exist.
mkdir -p result

##
# @brief Run benchmarks with varying numbers of requests and connections.
# 
# The script iterates over predefined numbers of requests and connections,
# runs the `redis-benchmark` tool for each combination, and saves the results
# in the `result/` directory.
for requests in 10000 100000 1000000
do
    for connections in 10 100 1000
    do
        echo "Running benchmark with $requests requests and $connections connections..."
        redis-benchmark -h 127.0.0.1 -p 9001 -t set,get -n $requests -c $connections > "result/result_${requests}_${connections}.txt"
    done
done

##
# @brief Print a completion message.
# Indicates that the benchmarking process is complete and results are saved.
echo "Benchmarking complete. Results saved in result/ directory."
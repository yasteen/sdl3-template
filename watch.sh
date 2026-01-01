#!/bin/bash
find ./src -name "*.h" -or -name "*.cpp" | entr -rc ./make.sh

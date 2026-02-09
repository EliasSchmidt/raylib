#!/bin/bash
gcc factory.c -o factory -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./factory

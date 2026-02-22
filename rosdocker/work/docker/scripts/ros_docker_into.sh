#!/usr/bin/env bash

docker exec \
    -u root \
    -it ros2 \
    env LANG=C.UTF-8 \
    /bin/bash

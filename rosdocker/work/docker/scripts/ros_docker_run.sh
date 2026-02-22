#!/usr/bin/env bash
#声明bash脚本
MONITOR_HOME_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )/../.." && pwd )"


local_host="$(hostname)"
user="${USER}"
uid="$(id -u)"
group="$(id -g -n)"
gid="$(id -g)"


echo "stop and rm docker" 
docker stop ros2 > /dev/null
docker rm -v -f ros2 > /dev/null

echo "start docker"
xhost +local:docker
docker run -it -d \
    --privileged=true \
    --name ros2 \
    -e DOCKER_USER="${user}" \
    -e USER="${user}" \
    -e DOCKER_USER_ID="${uid}" \
    -e DOCKER_GRP="${group}" \
    -e DOCKER_GRP_ID="${gid}" \
    -e DISPLAY="${DISPLAY}" \
    -v "${MONITOR_HOME_DIR}:/work" \
    -v "${XDG_RUNTIME_DIR}:${XDG_RUNTIME_DIR}" \
    -v /tmp:/tmp \
    --network host \
    fishros2/ros:foxy-desktop

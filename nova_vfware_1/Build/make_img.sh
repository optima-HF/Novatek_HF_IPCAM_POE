#! /bin/sh

IMAGE_PACK_DT=$(printf $(date "+%Y%m%d%H%M%S"))
REALTEK_SDK_DIR=/home/$(whoami)/work/realtek/ipcam/rts39xx_sdk_v5.1/out/rts3917n_base

unlink ${REALTEK_SDK_DIR}/target/usr/bin/ipcam

echo ${REALTEK_SDK_DIR}
cp ../../demo/IPC_RTS3917Nsc3336/vfware ${REALTEK_SDK_DIR}/target/usr/bin/ipcam -f
cd ${REALTEK_SDK_DIR}

echo "do make"
make 

echo "do make pack"
make pack

cd -

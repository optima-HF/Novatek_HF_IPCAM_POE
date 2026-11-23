#!/bin/bash
set -e

BASE_DIR=$(readlink -f "$0" | xargs dirname)
TEMPLATE_DIR=${BASE_DIR}/template
RTSKEY_DIR=${BASE_DIR}/public_key
BUILD_DIR=${BASE_DIR}/build
TOOLS_DIR=${BASE_DIR}/tools
IMAGE_DIR=${BASE_DIR}/images
RELEASE_DIR=${BASE_DIR}/release
SHA_DIR=${BASE_DIR}/sha256
SIG_DIR=${BASE_DIR}/signature
SIG_FILE_DIR=${BASE_DIR}/file_to_sign

echo ${LD_LIBRARY_PATH}
export LD_LIBRARY_PATH=${BASE_DIR}/lib
echo ${LD_LIBRARY_PATH}

[ -d ${BUILD_DIR} ] || mkdir ${BUILD_DIR}
[ -d ${RELEASE_DIR} ] || mkdir ${RELEASE_DIR}
[ -d ${SHA_DIR} ] || mkdir ${SHA_DIR}
[ -d ${SIG_FILE_DIR} ] || mkdir ${SIG_FILE_DIR}


# rootfs
gen_rootfs()
{
	echo "Generate signed root filesystem image rootfs.squashfs.signed"

	${TOOLS_DIR}/build_verity_img.py build \
		${TOOLS_DIR} \
		${IMAGE_DIR}/rootfs.squashfs \
		${RELEASE_DIR}/rootfs.squashfs.signed \
		${SIG_DIR}

}

gen_rootfs_sha()
{
        ${TOOLS_DIR}/build_verity_img.py sha \
                ${TOOLS_DIR} \
                ${IMAGE_DIR}/rootfs.squashfs \
                "/newroot" \
                "/dev/mtdblock4" \
                ${RELEASE_DIR}/rootfs.squashfs.signed \
		${SHA_DIR}
	cp ${IMAGE_DIR}/rootfs.squashfs.table ${SIG_FILE_DIR}/
	echo ${SIG_FILE_DIR} -----
}


build_image(){
        gen_rootfs
	# gen_user
}

get_sha(){
        gen_rootfs_sha
	# gen_user_sha
}

print_usage(){
        echo "usage: $PN [build | sha]"
}

PN="$0"

if [ $# -eq 0 ]; then
        build_image
elif [ $# -eq 1 ]; then
        case $1 in
                "build"):
                        #echo start
                        build_image
                        ;;
                "sha"):
                        #echo stop
                        get_sha
                        ;;
                *):
                        print_usage
                        ;;
        esac
else
        print_usage
fi

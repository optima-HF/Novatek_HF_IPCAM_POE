# HiFocus NT98533 delivery tree (headers + libvfware_hifocus.a + pack tools)
#   make              - link ipcam from prebuilt lib
#   make lib            - rebuild lib from sources (requires .c/.cpp)
#   make package-headers - build .a, remove app sources
#   make pack           - firmware pack (build vfware first)

.PHONY: all vfware lib install-prebuilt package-headers pack clean print

BUILD := Build/IPC_NT_98533_HF_C001

all: vfware

vfware:
	$(MAKE) -C $(BUILD) -j$$(nproc)

lib:
	$(MAKE) -C $(BUILD) pakLib VFWARE_PREBUILT=OFF

install-prebuilt:
	$(MAKE) -C $(BUILD) install-prebuilt VFWARE_PREBUILT=OFF

package-headers:
	./package_headers_only.sh

pack: vfware
	./packagingPack-hf.sh

clean:
	-$(MAKE) -C $(BUILD) clean
	-rm -rf pak/rootfs pak/release source/web_websocket_hf pak/web_tmp

print:
	$(MAKE) -C $(BUILD) print

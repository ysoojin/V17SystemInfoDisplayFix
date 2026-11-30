ARCHS = arm64 arm64e
TARGET = iphone:clang:latest:16.0
THEOS_PACKAGE_SCHEME = roothide
INSTALL_TARGET_PROCESSES = Preferences
include $(THEOS)/makefiles/common.mk
TWEAK_NAME = zzSystemInfoDisplayFix
zzSystemInfoDisplayFix_FILES = SystemInfoDisplayFix.c
zzSystemInfoDisplayFix_CFLAGS = -Wall -Wextra
zzSystemInfoDisplayFix_LIBRARIES = objc
include $(THEOS_MAKE_PATH)/tweak.mk

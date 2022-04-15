##############################################################################
##                                Fibration.                                ##
##                                                                          ##
##       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       ##
##                 Released under Artisan Software Licence.                 ##
##############################################################################

ifeq ($(strip $(AQ)),)
$(error "AQ was not found in your environment. You need to install the Slick Makefiles from github.com/aquefir/slick to continue.")
endif

include $(AQ)/lib/slick/base.mk

# name of project. used in output binary naming
PROJECT := fibration

# put a '1' for the desired target types to compile
EXEFILE := 1
SOFILE  :=
AFILE   :=

# space-separated path list for #includes
# <system> includes
INCLUDES :=
# "local" includes
INCLUDEL := src

# space-separated library name list
LIBS    := SDL2 uni_himem uni_str uni_err uni_log
LIBDIRS :=

# '3P' are in-tree 3rd-party dependencies
# 3PLIBDIR is the base directory
# 3PLIBS is the folder names in the base directory for each library
3PLIBDIR :=
3PLIBS   :=

# frameworks (macOS target only)
FWORKS :=

# sources
CFILES    := \
	src/annotation.c \
	src/display.c \
	src/main.c \
	src/textrast.c \
	src/util.c \
	src/gui.c
CPPFILES  :=
PUBHFILES :=
PRVHFILES := \
	src/annotation.h \
	src/display.h \
	src/textrast.h \
	src/util.h \
	src/gui.h

# test suite sources
TES_CFILES    :=
TES_CPPFILES  :=
TES_PUBHFILES :=
TES_PRVHFILES :=

#CFLAGS := -std=c99

# this defines all our usual targets
include $(AQ)/lib/slick/targets.mk

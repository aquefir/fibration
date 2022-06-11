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
LIBS    := SDL uni_himem uni_str uni_err uni_log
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
	src/main.c \
	src/textbox.c \
	src/tab.c \
	src/util.c
CPPFILES  :=
PUBHFILES :=
PRVHFILES := \
	src/textbox.h \
	src/gui.h \
	src/util.h

# test suite sources
TES_CFILES    :=
TES_CPPFILES  :=
TES_PUBHFILES :=
TES_PRVHFILES :=

#CFLAGS := -std=c99

# this defines all our usual targets
include $(AQ)/lib/slick/targets.mk

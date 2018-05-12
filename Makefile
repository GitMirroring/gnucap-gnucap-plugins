#$Id: Makefile.template,v 26.133 2013/08/18 04:30:00 al Exp $ -*- Makefile -*-
# Copyright (C) 2013 Rishabh Yadav
# Author: Rishabh Yadav <rishabh.ece.iitbhu@gmail.com>
#
# This file is part of "Gnucap", the Gnu Circuit Analysis Package
#
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 3, or (at your option)
# any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; if not, write to the Free Software
# Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA
# 02110-1301, USA.
#------------------------------------------------------------------------

# TODO: ask gnucap-conf

CXX = g++
CXXFLAGS = -shared -fPIC

PLUGIN_FILES = \
	c_alias_unalias.so \
	c_alter.so \
	c_aspice.so \
	c_cls.so \
	c_def_undef.so \
	c_echo.so \
	c_history.so \
	c_colon_comand.so \
	c_mdump.so \
	c_quit.so \
	c_rmcirc.so \
	c_setv.so \
	c_showmod.so \
	c_shell.so \
	c_strcmp.so \
	c_sysinfo.so \
	c_version.so

all: ${PLUGIN_FILES}

#Uncomment //T&	s(int r, int c); from m_matrix.h for this plugin to compile and work. 
PLUGIN_FILES += c_mdump.so

%.so: %.cc
	$(CXX) $(CXXFLAGS) -o $@ $<

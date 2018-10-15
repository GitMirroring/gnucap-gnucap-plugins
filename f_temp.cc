/*                             -*- C++ -*-
 * Copyright (C) 2018 Felix Salfelder
 * Author: same
 *
 * This file is part of "Gnucap", the Gnu Circuit Analysis Package
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA
 * 02110-1301, USA.
 */

/*--------------------------------------------------------------------------*/
#include <u_function.h>
#include <u_opt.h>
#include <globals.h>

// -uf compat hack
#ifndef _U_FUNC
typedef std::string fun_t;
#define to_fun_t to_string
#endif
/*--------------------------------------------------------------------------*/
namespace{
/*--------------------------------------------------------------------------*/
class temp_c : public FUNCTION {
public:
	fun_t eval(CS& Cmd, const CARD_LIST* Scope)const
	{
		return to_fun_t(OPT::temp_c);
	}
private:
} p_temp_c;
DISPATCHER<FUNCTION>::INSTALL d_tc(&function_dispatcher, "temp_c", &p_temp_c);
/*--------------------------------------------------------------------------*/
class temp_k : public FUNCTION {
public:
	fun_t eval(CS& Cmd, const CARD_LIST* Scope)const
	{
		return to_fun_t(OPT::temp_c + 273.15);
	}
private:
} p_temp_k;
// $temperature() in verilog ...
DISPATCHER<FUNCTION>::INSTALL d_tk(&function_dispatcher, "temp_k|temperature", &p_temp_k);
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
}
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/

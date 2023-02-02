/*$Id: s__solve.cc,v 26.138 2013/04/24 02:44:30 al Exp $ -*- C++ -*-
 * Copyright (C) 2001 Albert Davis
 * Author: Albert Davis <aldavis@gnu.org>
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
 *------------------------------------------------------------------
 * solve one step of a transient or dc analysis
 * use umfpack matrix for debugging numerical issues
 * (this is terribly slow).
 */
//testing=script 2006.07.14
#include "e_cardlist.h"
#include "u_status.h"
#include "e_node.h"
#include "s__.h"
#include "m_umfpack.h"
/*--------------------------------------------------------------------------*/
//	bool	SIM::solve(int,int);
//	void	SIM::finish_building_evalq();
//	void	SIM::advance_time();
//	void	SIM::set_flags();
//	void	SIM::clear_arrays();
//	void	SIM::evaluate_models();
//	void	SIM::set_damp();
//	void	SIM::load_matrix();
//	void	SIM::solve_equations();
/*--------------------------------------------------------------------------*/
static bool converged = false;
/*--------------------------------------------------------------------------*/
bool SIM::solve(OPT::ITL itl, TRACE trace)
{ untested();
  assert(_sim->_loadq.empty());
  converged = false;
  int convergedcount = 0;
  
  _sim->reset_iteration_counter(iSTEP);
  advance_time();

  _sim->_damp = OPT::dampmax;
 
  do{ untested();
    if (trace >= tITERATION) { untested();
      print_results(static_cast<double>(-_sim->iteration_number()));
    }
    set_flags();
    clear_arrays();
    finish_building_evalq();
    
    _sim->count_iterations(iPRINTSTEP);
    _sim->count_iterations(iSTEP);
    _sim->count_iterations(_sim->_mode);
    _sim->count_iterations(iTOTAL);
    
    evaluate_models();

    if (converged) { untested();
      if (_sim->_limiting) { untested();
	error(bDEBUG, "converged beyond limit, resetting limit\n");
	_sim->set_limit();
	convergedcount = 0;
      }else{ untested();
	++convergedcount;
      }
    }else{ untested();
      convergedcount = 0;
    }
    if (convergedcount <= OPT::itermin) { untested();
      converged = false;
    }else{ untested();
    }
      
    if (!converged || !OPT::fbbypass || _sim->_damp < .99) { untested();
      set_damp();
      load_matrix();
      solve_equations();
    }else{ untested();
      _sim->_loadq.clear();
    }
  }while (!converged && !_sim->exceeds_iteration_limit(itl));

  return converged;
}
/*--------------------------------------------------------------------------*/
bool SIM::solve_with_homotopy(OPT::ITL itl, TRACE trace)
{ untested();
  solve(itl, trace);
  trace2("plain", _sim->_iter[iSTEP], OPT::gmin);
  if (!converged && OPT::itl[OPT::SSTEP] > 0) { untested();
    int save_itermin = OPT::itermin;
    OPT::itermin = 0;
    double save_gmin = OPT::gmin;
    OPT::gmin = 1;
    while (_sim->_iter[iPRINTSTEP] < OPT::itl[OPT::SSTEP] && OPT::gmin > save_gmin) { untested();
      //CARD_LIST::card_list.precalc();
      _sim->set_inc_mode_no();
      solve(itl, trace);
      if (!converged) { untested();
	trace2("fail", _sim->_iter[iSTEP], OPT::gmin);
	OPT::gmin *= 3.5;
      }else{ untested();
	trace2("success", _sim->_iter[iSTEP], OPT::gmin);
	OPT::gmin /= 4;
      }
    }
    OPT::itermin = save_itermin;
    OPT::gmin = save_gmin;
    //CARD_LIST::card_list.precalc();
    solve(itl, trace);
    if (!converged) { untested();
      trace2("final fail", _sim->_iter[iSTEP], OPT::gmin);
    }else{ untested();
      trace2("final success", _sim->_iter[iSTEP], OPT::gmin);
    }
  }else{ untested();
  }
  return converged;
}
/*--------------------------------------------------------------------------*/
/* finish_building_evalq
 * This function scans the circuit to queue for evaluation anything 
 * that is relevant that the devices missed themselves.
 * For now, it scans the whole circuit, but this will change.
 * This is slow, but the result is still faster than not having a queue.
 * The plan is .. every node knows whether it needs eval or not, and
 * only those nodes needing eval will be scanned.
 * Its purpose is to catch nodes that wake up after being dormant
 */
void SIM::finish_building_evalq(void)
{ untested();
  ::status.queue.start();
  CARD_LIST::card_list.tr_queue_eval();
  ::status.queue.stop();
}
/*--------------------------------------------------------------------------*/
void SIM::advance_time(void)
{ untested();
  ::status.advance.start();
  static double last_iter_time;
  if (_sim->_time0 > 0) { untested();
    if (_sim->_time0 > last_iter_time) {	/* moving forward */
      notstd::copy_n(_sim->_v0, _sim->_total_nodes+1, _sim->_vt1);
      CARD_LIST::card_list.tr_advance();
    }else{				/* moving backward */
      /* don't save voltages.  They're wrong! */
      /* instead, restore a clean start for iteration */
      notstd::copy_n(_sim->_vt1, _sim->_total_nodes+1, _sim->_v0);
      CARD_LIST::card_list.tr_regress();
    }
  }else{ untested();
    CARD_LIST::card_list.dc_advance();
  }
  last_iter_time = _sim->_time0;
  ::status.advance.stop();
}
/* last_iter_time is initially 0 by C definition.
 * On subsequent runs it will start with an arbitrary positive value.
 * _sim->_time0 starts at either 0 or the ending time of the last run.
 * In either case, (time0 > last_iter_time) is false on the first step.
 * This correctly results in "don't save voltages..."
 */
/*--------------------------------------------------------------------------*/
void SIM::set_flags()
{ untested();
  _sim->_limiting = false;
  _sim->_fulldamp = false;
  
  if (OPT::incmode == false) { untested();
    _sim->set_inc_mode_no();
  }else if (_sim->inc_mode_is_bad()) { untested();
    _sim->set_inc_mode_no();
  }else if (!((_sim->iteration_number() + 1) % OPT::itl[OPT::TRLOW])) { untested();
    _sim->set_inc_mode_no();
  }else if (_sim->is_iteration_number(0)) { untested();
    // leave it as is
  }else{ untested();
    _sim->set_inc_mode_yes();
  }

  _sim->_bypass_ok = 
    (is_step_rejected()  ||  _sim->_damp < OPT::dampmax*OPT::dampmax)
    ? false : bool(OPT::bypass);
}
/*--------------------------------------------------------------------------*/
void SIM::clear_arrays(void)
{ untested();
  if (!_sim->is_inc_mode()) {			/* Clear working array */
    _sim->_aa.zero();
    _sim->_aa.dezero(OPT::gmin);		/* gmin fudge */
    std::fill_n(_sim->_i, _sim->_aa.size()+1, 0);
  }else{ untested();
  }
  // assert(_sim->_loadq.empty());
}
/*--------------------------------------------------------------------------*/
void SIM::evaluate_models()
{ untested();
  ::status.evaluate.start();
  if (OPT::bypass) { untested();
    converged = true;
    swap(_sim->_evalq, _sim->_evalq_uc);
    while (!_sim->_evalq->empty()) { untested();
      converged &= _sim->_evalq->front()->do_tr();
      _sim->_evalq->pop_front();
    }
  }else{ untested();
    _sim->_evalq_uc->clear();
    converged = CARD_LIST::card_list.do_tr();
  }
  while (!_sim->_late_evalq.empty()) { //BUG// encapsulation violation
    converged &= _sim->_late_evalq.front()->do_tr_last();
    _sim->_late_evalq.pop_front();
  }
  ::status.evaluate.stop();
}
/*--------------------------------------------------------------------------*/
void SIM::set_damp()
{ untested();
  if (_sim->is_second_iteration() && !converged && OPT::dampstrategy&dsINIT) { untested();
    _sim->_damp = OPT::dampmin;
  }else if (_sim->is_first_iteration()  ||  converged) { untested();
    _sim->_damp = OPT::dampmax;
  }else if (_sim->_fulldamp) { untested();
    _sim->_damp = OPT::dampmin;
  }else{ untested();
    _sim->_damp = OPT::dampmax;
  }
  trace1("", _sim->_damp);
}
/*--------------------------------------------------------------------------*/
void SIM::load_matrix()
{ untested();
  ::status.load.start();
  if (OPT::traceload && _sim->is_inc_mode()) { untested();
    while (!_sim->_loadq.empty()) { untested();
      _sim->_loadq.back()->tr_load();
      _sim->_loadq.pop_back();
    }
  }else{ untested();
    _sim->_loadq.clear();
    CARD_LIST::card_list.tr_load();
  }
  assert(_sim->_loadq.empty());
  ::status.load.stop();
}
/*--------------------------------------------------------------------------*/
void SIM::solve_equations()
{ untested();
  ::status.lud.start();
#if 0
  _sim->_lu.lu_decomp(_sim->_aa, bool(OPT::lubypass && _sim->is_inc_mode()));
#else
  size_t size(_sim->_aa.size());
  UmfpackMatrix M(size);
  BSMATRIX<double> const& in = _sim->_aa;
  for(int i=0; i<size; ++i){ itested();

    double t = in.d(i+1, i+1);
    if(t){ itested();
      M.add_transpose(i, i, t);
    }else{ itested();
    }

    for(int j=in.lownode(i+1)-1; j<i; ++j){ itested();
      // _lownode[r] <= c
      double t = in.l(i+1, j+1);
      if(t){ itested();
	M.add_transpose(j, i, t);
      }else{ itested();
      }

    }
    for(int j=in.lownode(i+1)-1; j<i; ++j){ itested();
      double t = in.u(j+1, i+1);
      if(t){ itested();
	M.add_transpose(i, j, t);
      }else{ itested();
      }
    }


#if 0
    for(int j=0; j<size; ++j){ itested();
      double t=_sim->_aa.s(i+1,j+1);
      if(t){ itested();
	M.add_transpose(j, i, t);
      }else{ itested();
      }
    }
#endif
  }
#endif
  ::status.lud.stop();

  ::status.back.start();
#if 0
  _sim->_lu.fbsub(_sim->_v0, _sim->_i, _sim->_v0);
#else
//  _v0 = M^{-1} _i
  double* v=&_sim->_v0[1];
  double* i=&_sim->_i[1];
  try{
    umfpackSolve(M, v, i);
  }catch (UmfpackError const& e){ itested();
    error(bWARNING, "Umfpack exception: " + std::string(e.what()) + "\n");
    incomplete(); // what to expect?
    _sim->mark_inc_mode_bad();
    converged = false;
  }
#endif
  ::status.back.stop();
  
  if (_sim->_nstat) { untested();
    // mixed mode
    for (int ii = _sim->_lu.size(); ii >= 1; --ii) { untested();
      _sim->_nstat[ii].set_a_iter();
    }
  }else{ untested();
    // pure analog
    untested();
  }
}
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
// vim:ts=8:sw=2:noet:

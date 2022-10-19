#include "u_probe.h"

// needs to be merged into element probes somehow
class SENS_PROBE : public PROBE_BASE{
public:
	SENS_PROBE(ELEMENT const& e, std::string const& s, double wt=1.) : PROBE_BASE(s, &e), _e(e) {
		set_label(s+"("+e.long_label()+")");
		_wt = wt;
	}

private:
	void load_sens_(COMPLEX* rhs) const{ untested();
		auto n1=_e.n_(0);
		auto n2=_e.n_(1);

		if(n1.m_()){ untested();
			rhs[n1.m_()] = _wt;
		}else{ untested();
		}
		if(n2.m_()){ untested();
			rhs[n2.m_()] = -_wt;
		} else { untested();
			// weird, _sens[0] shouldnt do anything
		}
	}

  double value()const{ return 0; }
private:
  ELEMENT const& _e;
  double _wt;
};

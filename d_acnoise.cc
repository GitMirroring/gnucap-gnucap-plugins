#include <e_elemnt.h>
#include <globals.h>
#include <io_trace.h>
#include <u_xprobe.h>
#include <u_status.h>

/*--------------------------------------------------------------------------*/
typedef int uint_t;
/*--------------------------------------------------------------------------*/
namespace{
/*--------------------------------------------------------------------------*/
// sim_data?
static std::vector<COMPLEX> noises;
/*--------------------------------------------------------------------------*/
class WHITE_NOISE : public ELEMENT {
private:
  explicit WHITE_NOISE(const WHITE_NOISE& p) :ELEMENT(p) {}
public:
  explicit WHITE_NOISE()	:ELEMENT() {}
public: // make noise
  double do_noise() const { untested();
	  // Assumed that everything is evaluated as AC was called just before
	  // invariant ?? :
	  double opower = 0;

	  double i_noise_r = mfactor()*value();
	  uint_t n1 = _n[OUT1].m_();
	  uint_t n2 = _n[OUT2].m_();
	  COMPLEX v = noises[n1] - noises[n2];

	  double noisepow = std::norm(v)*i_noise_r; // "norm" is the squared amplitude

	  trace5("WHITE_NOISE::do_noise", long_label(), noisepow, i_noise_r, value(), v);
	  return noisepow;
  }
/*--------------------------------------------------------------------------*/
private: // override virtual
  char	   id_letter()const	{return '\0';}
  std::string value_name()const {return "amplitude";}
  std::string dev_type()const	{return "white_noise";}
  int	   max_nodes()const	{return 2;}
  int	   min_nodes()const	{return 2;}
  int	   matrix_nodes()const	{return 2;}
  int	   net_nodes()const	{return 2;}
  bool	   has_iv_probe()const  {return false;}
  bool	   use_obsolete_callback_parse()const {return false;}
  CARD*	   clone()const		{return new WHITE_NOISE(*this);}
  void     precalc_last(){ untested();
	  ELEMENT::precalc_last();
	  trace1("", mfactor());
  }
  void	   tr_iwant_matrix()	{}
  void     tr_begin() {}
  void	   tr_load()		{}
  void	   tr_unload()		{}
//  double   tr_input()const	{untested(); return _m0.c0 + _m0.c1 * tr_involts();}
//  double   tr_involts_limited()const {return tr_outvolts_limited();}
//  double   tr_input_limited()const {return _m0.c0+_m0.c1*tr_involts_limited();}
  void	   ac_iwant_matrix()	{}
  void     ac_begin()           { untested();
	  trace1("ac_begin", mfactor());
  }
  void	   do_ac() {}
  void	   ac_load()		{}
private: // purely virtual in ELEMENT
  double   tr_involts()const	{return tr_outvolts();}
  double  tr_involts_limited()const	{ return 0.; }
  COMPLEX  ac_involts()const	{return ac_outvolts();}

private:
  std::string port_name(int i)const {
    assert(i >= 0);
    assert(i < 2);
    static std::string names[] = {"p", "n"};
    return names[i];
  }
} ww; // WHITE_NOISE
static DISPATCHER<CARD>::INSTALL dwn(&device_dispatcher, "white_noise", &ww);
/*--------------------------------------------------------------------------*/
class FLICKER_NOISE : public ELEMENT {
private:
  explicit FLICKER_NOISE(const FLICKER_NOISE& p) :ELEMENT(p) {}
public:
  explicit FLICKER_NOISE()	:ELEMENT() {}
public: // make noise
  double do_noise() const
  { untested();
  // Assumed that everything is evaluated as AC was called just before
  // invariant ?? :
    double opower = 0;
  
    double i_noise_r = mfactor()*value()/_sim->_freq;
    uint_t n1 = _n[OUT1].m_();
    uint_t n2 = _n[OUT2].m_();
    COMPLEX v = noises[n1] - noises[n2];
  
    double noisepow = std::norm(v)*i_noise_r; // "norm" is the squared amplitude
  
    trace5("FLICKER_NOOISE::do_noise", long_label(), noisepow, i_noise_r, value(), v);
    return noisepow;
  }
/*--------------------------------------------------------------------------*/
private: // override virtual
  char	   id_letter()const	{return '\0';}
  std::string value_name()const {return "amplitude";}
  std::string dev_type()const	{return "white_noise";}
  int	   max_nodes()const	{return 2;}
  int	   min_nodes()const	{return 2;}
  int	   matrix_nodes()const	{return 2;}
  int	   net_nodes()const	{return 2;}
  bool	   has_iv_probe()const  {return false;}
  bool	   use_obsolete_callback_parse()const {return false;}
  CARD*	   clone()const		{return new FLICKER_NOISE(*this);}
  void     precalc_last(){ untested();
	  ELEMENT::precalc_last();
	  trace1("", mfactor());
  }
  void	   tr_iwant_matrix()	{}
  void     tr_begin() {}
  void	   tr_load()		{}
  void	   tr_unload()		{}
//  double   tr_input()const	{untested(); return _m0.c0 + _m0.c1 * tr_involts();}
//  double   tr_involts_limited()const {return tr_outvolts_limited();}
//  double   tr_input_limited()const {return _m0.c0+_m0.c1*tr_involts_limited();}
  void	   ac_iwant_matrix()	{}
  void     ac_begin()           { untested();
	  trace1("ac_begin", mfactor());
  }
  void	   do_ac() {}
  void	   ac_load()		{}
private: // purely virtual in ELEMENT
  double   tr_involts()const	{return tr_outvolts();}
  double  tr_involts_limited()const	{ return 0.; }
  COMPLEX  ac_involts()const	{return ac_outvolts();}

private:
  std::string port_name(int i)const {
    assert(i >= 0);
    assert(i < 2);
    static std::string names[] = {"p", "n"};
    return names[i];
  }
} ff; // FLICKER_NOISE
static DISPATCHER<CARD>::INSTALL dfn(&device_dispatcher, "flicker_noise", &ff);
/*--------------------------------------------------------------------------*/
class MEAS_NOISE : public ELEMENT {
private:
  explicit MEAS_NOISE(const MEAS_NOISE& p) :ELEMENT(p) {}
public:
  explicit MEAS_NOISE()		:ELEMENT() {}
private: // override virtual
  char	   id_letter()const	{return '\0';}
  std::string value_name()const {return "#";}
  std::string dev_type()const	{return "meas_noise";}
  uint_t	   max_nodes()const	{return 1;}
  uint_t	   min_nodes()const	{return 1;}
  uint_t	   matrix_nodes()const	{return 1;}
  uint_t	   net_nodes()const	{return 1;}
  CARD*	   clone()const		{return new MEAS_NOISE(*this);}
  void	   tr_iwant_matrix()	{}
  void	   ac_iwant_matrix()	{}
//double   tr_involts()const	{return dn_diff(_n[IN1].v0(), _n[IN2].v0());}
//double   tr_involts_limited()const {return tr_involts();}
  // double   ac_probe_num(const std::string&)const;
private: // purely virtual in ELEMENT
  double  tr_involts()const{ return 0.; }
  double  tr_involts_limited()const	{ return 0.; }
  COMPLEX ac_involts()const{ return 0.; }
  XPROBE   ac_probe_ext(const std::string&)const;

  void     precalc_last(){ untested();
	  ELEMENT::precalc_last();
	  trace1("", mfactor());
  }
private:
  std::string port_name(uint_t i)const {
    assert(i < 1);
    static std::string names[] = {"p"};
    return names[i];
  }
}pp;
static DISPATCHER<CARD>::INSTALL d(&device_dispatcher, "noise_probe|meas_noise", &pp);
/*--------------------------------------------------------------------------*/
double do_noise(CARD_LIST const& cl)
{
  double o_power = 0;
  for (auto ci=cl.begin(); ci!=cl.end(); ++ci) {
    // trace_func_comp();
	 auto& c = **ci;
	 if(c.is_device()){
		 if(auto n=dynamic_cast<WHITE_NOISE const*>(&c) ){
			 o_power += n->do_noise();
		 }else if(auto n=dynamic_cast<FLICKER_NOISE const*>(&c) ){
			 o_power += n->do_noise();
		 }else{
		 }
		 if( auto s=c.subckt() ){
			 o_power += do_noise(*s);
		 }
	 }else{
	 }
  }
  return o_power;
}
/*--------------------------------------------------------------------------*/
inline void set_sens_port(const node_t& n1, const node_t& n2)
{
  noises.resize(CKT_BASE::_sim->_total_nodes+1);
  noises.clear();

  if(n1.m_()){ untested();
  }else{ untested();
  }
  noises[n1.m_()] = 1.;
  if(n2.m_()){ untested();
    noises[n2.m_()] = -1.;
  } else { untested();
    // weird, _sens[0] shouldnt do anything
  }
}
/*--------------------------------------------------------------------------*/
inline COMPLEX port_noise(const node_t& n1, const node_t& n2){
  set_sens_port(n1,n2);
  ::status.back.start();
  CKT_BASE::_sim->_acx.fbsubt(noises.data());
  ::status.back.stop();
  double a = do_noise(CARD_LIST::card_list);
  trace1("port_noise", a);
  return a;
}
/*--------------------------------------------------------------------------*/
XPROBE MEAS_NOISE::ac_probe_ext(const std::string& x)const
{
  if (Umatch(x, "n{oise} ")) {
	// then there are two ways:
	// - put acx^T^-1 ( ... 1 ...) into sim->_ac
	//   then collect noise contribution from each component (-uf)
	// - ask each component to stamp noise contribution into M (real?)
	//   obtain X = acx^T^-1 ( ... 1 ...)
	//   compute X^T M X. should be diagonal, since M=M^T and (AB)^T=B^T A^T.
	//   sum sqrt(diagonal)
    return XPROBE(port_noise(_n[0], node_t(&ground_node)));
  }else{ untested();
    return ELEMENT::ac_probe_ext(x);
  }
}
/*--------------------------------------------------------------------------*/

} // anonymous

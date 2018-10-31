GNUCAP_CONF = $(shell which gnucap-conf$(SUFFIX))
PACKAGE_NAME = gnucap-sim

include Make.override

CXX = $(shell $(GNUCAP_CONF) --cxx)
GNUCAP_CPPFLAGS = $(shell $(GNUCAP_CONF) --cppflags) -DADD_VERSION -DPIC
GNUCAP_CXXFLAGS = $(shell $(GNUCAP_CONF) --cxxflags)
GNUCAP_LDFLAGS = $(shell $(GNUCAP_CONF) --ldflags)
GNUCAP_LIBDIR   = $(shell $(GNUCAP_CONF) --libdir)
GNUCAP_PKGLIBDIR = $(shell $(GNUCAP_CONF) --pkglibdir)
GNUCAP_EXEC_PREFIX = $(shell $(GNUCAP_CONF) --exec-prefix)
#	 GNUCAP_PREFIX = $(shell $(GNUCAP_CONF) --prefix)
# TODO complete gnucap-conf
GNUCAP_PREFIX   = $(shell $(GNUCAP_CONF) --exec-prefix)# BUG, should be prefix!
GNUCAP_PKGLIBDIR = $(GNUCAP_LIBDIR)/gnucap
GNUCAP_DOCDIR = $(GNUCAP_PREFIX)/share/doc

GNUCAP_CXXFLAGS+= -fPIC -shared
PLUGIN_FILES = \
	d_acnoise.so \
	f_temp.so \
	s_sens.so \
	s_sparam.so \
	s_tr_umf.so


s_sens_SOURCES = c_prbcmd.cc s__out.cc s__solve.cc s__init.cc \
					  d_res.cc d_cs.cc d_admit.cc
#s_sens.cc

s_sparam_SOURCES = s_sparam.cc
d_acnoise_SOURCES = d_acnoise.cc

all: $(EXEC_FILES) ${PLUGIN_FILES} ${CHECK_PLUGINS}
s_tr_umf.o: s_tr.cc s__solve_umf.cc


OBJS=
s_sens.so: OBJS=${s_sens_SOURCES:%.cc=%.o}

s_sens.so: ${s_sens_SOURCES:%.cc=%.o}

CLEANFILES = ${EXEC_FILES} *.so *.o

SPARAM_LIBS=-lgsl -lblas
TR_UMF_LIBS=-lumfpack

%.so: %.o
	$(CXX) $(CXXFLAGS) $(GNUCAP_CXXFLAGS) $(CPPFLAGS) $(GNUCAP_CPPFLAGS) -o $@ $< $(OBJS) ${SPARAM_LIBS} ${LIBS}

s_tr_umf.so: LIBS=${TR_UMF_LIBS}
# %.so: %.cc
# 	$(CXX) $(CXXFLAGS) $(GNUCAP_CXXFLAGS) $(CPPFLAGS) $(GNUCAP_CPPFLAGS) -o $@ $< ${SPARAM_LIBS}

%.o: %.cc
	$(CXX) $(CXXFLAGS) $(GNUCAP_CXXFLAGS) $(CPPFLAGS) $(GNUCAP_CPPFLAGS) -o $@ -c $<

check: all
	${MAKE} $@ -C tests

d_sc2.so: $(s_sens_OBJS)
	$(CXX) -shared $+ -o $@ ${LIBS}

.PHONY: check

install: $(EXEC_FILES) ${PLUGIN_FILES}
	-install -d $(DESTDIR)/$(GNUCAP_PKGLIBDIR)
	install $(PLUGIN_FILES) $(DESTDIR)/$(GNUCAP_PKGLIBDIR)

	install -d $(DESTDIR)$(GNUCAP_DOCDIR)/$(PACKAGE_NAME)
	install README $(DESTDIR)$(GNUCAP_DOCDIR)/$(PACKAGE_NAME)

	install -d $(DESTDIR)$(GNUCAP_DOCDIR)/$(PACKAGE_NAME)/examples
	install $(EXAMPLES) $(DESTDIR)$(GNUCAP_DOCDIR)/$(PACKAGE_NAME)/examples

clean:
	rm -f $(CLEANFILES)

distclean: clean
	rm Make.override

Make.override:
	[ -e $@ ] || echo "# here you may override settings" > $@

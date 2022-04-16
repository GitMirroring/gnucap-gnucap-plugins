# this file is part of gnucap-geda
# (c) 2012-13 Felix Salfelder
# license: GPLv3+

MODULE = ../src/.libs/lang_geda.so
GNUCAP_FLAGS = -a $(MODULE)
GNUCAP_FLAGS+=-c "set_symbolpath $(srcdir)/symbols"

GNUCAP_ENV = export GUILE_WARN_DEPRECATED=no LD_LIBRARY_PATH=../src/.libs$(LD_LIBRARY_PATH:%=:%);
GNUCAP = $(shell echo gnucap | sed -e '$(transform)')
GNUCAP_GEDA = ../gnucap-geda

AM_TESTS_ENVIRONMENT = \
    export PATH='../src:$(PATH)'\
           GNUCAP='$(GNUCAP)'\
           REDIRECT='exec 2>&9'\
           MAKEFLAGS=--no-print-directory \
           srcdir='$(srcdir)';
#	 GUILE_WARN_DEPRECATED=no;

TEST_EXTENSIONS = .sh .sch .gc
GC_LOG_COMPILER = $(top_srcdir)/tests/gc_log_compiler
SCH_LOG_COMPILER = $(top_srcdir)/tests/sch_log_compiler
AM_TESTS_FD_REDIRECT = 9>&2
EG_TESTS = \
	comment.1.sch \
	connect.1.sch \
	connect.2.sch \
	connect.3.sch \
	connect.4.sch \
	connect.5.sch \
	connect.6.sch \
	connect.7.sch \
	D_Latch.sch \
	eg1.sch \
	eg1a.sch \
	eg15.sch \
	eg2.sch \
	eg2b.sch \
	eg25.sch \
	eg26.sch \
	eg3.sch \
	eg34.sch \
	eg34b.sch \
	eg4.sch \
	eg42.sch \
	eg43.sch \
	eg5.sch

BROKEN_EG_TESTS = \
	eg32.sch

ER_TESTS = eg1_recon.sh \
           eg15_recon.sh \
           eg2_recon.sh \
           eg2b_recon.sh \
           eg25_recon.sh \
           eg26_recon.sh \
           eg3_recon.sh \
           eg34_recon.sh \
           eg4_recon.sh \
           eg42_recon.sh \
           eg43_recon.sh \
           eg5_recon.sh

DISTCLEANFILES = $(EG_TESTS:%.sch=%.gc) $(ER_TESTS:%.sh=%.gc) *.out

XFAIL_TESTS = ${CUSTOM_XFAIL_TESTS}

# empty line in comment, breaks counter.
XFAIL_TESTS += comment.1.sch

# ground in submodules causes trouble
XFAIL_TESTS += auto_top.1g.gc

# promiscuous incomplete
XFAIL_TESTS += auto_top.4.gc


# something wrong with lm741 symbol (pinseq?)
# need workaround.
XFAIL_TESTS += eg25_recon.gc

# need to think about pinlabels and pinnumbers
XFAIL_TESTS += eg26_recon.gc

# a Text element starting with a component name confuses find_type_in_string
XFAIL_TESTS += eg34b.sch

GC_TESTS = \
	$(SCHEMATICS:%.sch=%.gc) \
	convert.gc \
	dlatch_tr.gc \
	inv_tr.gc \
	divide_by_two.gc \
	hide.1.gc \
	invtb.gc \
	d_gedasckt.1.gc \
	error.1.gc \
	notfound.gc \
	switch.1.gc \
	symbol.0.gc \
	symbol.1.gc \
	verilog.gc \
	verilog_place.gc

SH_TESTS = \
	nets.sh \
	bogus.sh

EX_TESTS = \
	comparator.sh \
	freqdiv.sh \
	osc.sh \
	trigger.sh

${SH_TESTS:%.sh=%.log}: .P
${EX_TESTS:%.sh=%.log}: .P

TESTS = $(EG_TESTS) \
        $(ER_TESTS) \
        $(EX_TESTS) \
        $(GC_TESTS) \
        $(SH_TESTS)

# each of these induce a test.
SCHEMATICS = \
	auto_top.1.sch \
	auto_top.1s.sch \
	auto_top.1g.sch \
	auto_top.1ge.sch \
	auto_top.2.sch \
	auto_top.3.sch \
	auto_top.3a.sch \
	auto_top.3b.sch \
	auto_top.4.sch \
	buf.1.sch \
	buf.2.sch \
	d_gedasckt.2.sch \
	d_gedasckt.3.sch \
	d_gedasckt.4.sch \
	d_gedasckt.5.sch \
	d_gedasckt.6.sch \
	d_gedasckt.7.sch \
	nesting.sch \
	spice.sch \
	rail.sch \
	res_net.sch \
	rc.2.sch \
	rc.sch \
	res.sch \
	short.sch \
	testbench.sch

$(SCHEMATICS:%.sch=%.gc.out): %.gc.out: $(PWD)/%.sch

# FIXME: these include extra files, find them where they are.
nesting.gc.out: $(PWD)/nesting.sch
spice.gc.out: $(PWD)/spice_foo.sp
testbench.gc.out: $(PWD)/dut.sch
divide_by_two.gc.out dlatch_tr.out: $(PWD)/D_Latch.sch
invtb.gc.out divide_by_two.gc.out inv_tr.gc.out: $(PWD)/CMOS_Inverter.sch
divide_by_two.gc.out: $(PWD)/divide_by_two.sch
invtb.gc.out: $(PWD)/invtb.sch
switch.1.gc.out: $(PWD)/switch.1.sch

auto_top.1.gc.out: $(PWD)/auto_dut.1.sch
auto_top.1.gc.out: $(PWD)/auto_top.1.sch

auto_dut.1s.gc.out: $(PWD)/auto_dut.1s.sch
auto_top.1s.gc.out: $(PWD)/auto_top.1s.sch

auto_top.2.gc.out: $(PWD)/auto_dut.2.sch
auto_top.3.gc.out: $(PWD)/auto_dut.3.sch
auto_top.3a.gc.out: $(PWD)/auto_dut.3a.sch
auto_top.3b.gc.out: $(PWD)/auto_dut.3b.sch
auto_top.4.gc.out: $(PWD)/auto_dut.3.sch

auto_top.1ge.gc.out: $(PWD)/auto_dut.3a.sch
auto_top.1s.gc.out: $(PWD)/auto_dut.3a.sch

$(ER_TESTS) $(SH_TESTS): %.sh: ref/%.out
	@echo "#!/bin/sh" > $@
	@echo "set -e" >> $@
	@echo "exec 2>&9" >> $@
	@echo "diff -wrup $< $*.out || exit 1" >> $@
	@echo "rm $*.out" >> $@
	@chmod +x $@

EXTRA_CMD=

# BUG: srcdir hardwired.
$(EG_TESTS:%=%.out): %.sch.out: %.sch
	echo -e $(EXTRA_CMD)\\n \
	gschem\\n \
	geda $(srcdir)/$*.sch module device=main\\n \
	verilog\\n \
	list main\\n \
	end | $(GNUCAP) $(GNUCAP_FLAGS) \
	                $(VLIB_FILES:%=-i $(abs_top_srcdir)/include/%) | \
	   sed -e '/^default plugins/d' -e '/^lang_geda/d'  $(EXTRA_SED_ARG) | \
	   sed -e '/^parameter /d' $(EXTRA_SED_ARG) | \
	   sed -e 's/ $$//' $(EXTRA_SED_ARGS) > $@

#sed -e '1,/^\/\/v /d' |
#sed -e '/^\/\/v /d' |

$(ER_TESTS:%.sh=%.gc): %_recon.gc: %.out
	@echo creating $@
	@echo verilog > $@
	@echo include $(srcdir)/ref/$*.sch.out >> $@
	@echo gschem >> $@
	@echo list main >> $@
	@echo end >> $@

# gnucap-uf warns about pinlable collision.
eg34.sch.out: EXTRA_CMD=options nowarn
eg26.sch.out: EXTRA_CMD=options nowarn

nets.sch.out: .P
nets.sch.out: nets.sch
	$(GNUCAP_ENV) $(GNUCAP_GEDA) $(GNUCAP_FLAGS) $< |grep ^net | wc -l > $@

$(ER_TESTS:%.sh=%.log): %.log: %.out
# $(EG_TESTS:%.sch=%.log): %.log: %.sch.out
# $(SH_TESTS:%.sh=%.log): %.log: %.out

bogus.sch.out: .P
bogus.sch.out: $(PWD)/bogus.sch
	$(GNUCAP_ENV) $(GNUCAP_GEDA) $(GNUCAP_FLAGS) $< > $@

%.reg: %.test %.ref
	diff $+

$(PWD)/%.sch: $(abs_srcdir)/%.sch
	$(LN_S) $< . || :

$(PWD)/%.sp: $(abs_srcdir)/%.sp
	$(LN_S) $< . || :

%.test: %.gc
	$(GNUCAP) -a ../src/.libs/lang_geda.so < $< | grep '^[a-zA-Z0-9]*=' > $@

res_net.gc.out testbench.gc.out: GC_INCLUDES+=-i $(abs_top_srcdir)/include/analog.v
convert.sch.out: $(PWD)/res_net.sch

auto_top.1.gc.out: GC_INCLUDES+=-i $(abs_top_srcdir)/include/analog.v

EXTRA_SED_ARG =
EXTRA_DIFF_ARG =
VLIB_FILES =

$(EG_TESTS:%.sch=%_recon.out): %_recon.out: %.out
# $(EG_TESTS:%.sch=%.log): %.log: %.out

$(ER_TESTS:%.sh=%.log): %.log: %.out

$(GC_TESTS:%=%.out): %.out: %
	echo gctest...
	$(GNUCAP_ENV) $(GNUCAP) $(GNUCAP_FLAGS) $(GC_INCLUDES) < $< | \
		sed -e '/^default plugins/d'  -e '/^lang_geda/d' | \
		sed -e '/^parameter /d' $(EXTRA_SED_ARG)| \
		grep -v ^@ > $@

testbench.gc.out: EXTRA_SED_ARG=-e '/^parameter /d'
# $(GC_TESTS:%.gc=%.out): EXTRA_SED_ARG=-e '1,/^\/\/v /d'
$(GC_TESTS:%=%.out): EXTRA_SED_ARG=-e '1,/^stashing as/d'
$(GC_TESTS:%=%.out): EXTRA_SED_ARG+=-e '/^\/\/v /d'
spice.gc.out: EXTRA_SED_ARG=-e '1,/^core-lib version/d' -e 's/499999.*$$/5/'
res_net.gc.out: EXTRA_SED_ARG += -e 's/4999.*$$/5/'
verilog.gc.out: EXTRA_SED_ARG=-e '1,/^stashing as/d'
verilog_place.gc.out: EXTRA_SED_ARG=-e '1,/^stashing as/d'
notfound.gc.out: EXTRA_SED_ARG=-e '1,/^core-lib version/d'
bogus.gc.out: EXTRA_SED_ARG=
rc.2.gc.out: EXTRA_SED_ARG += -e 's/675.*$$/675/'
rc.gc.out: EXTRA_SED_ARG += -e '/vn2/s\#0\.11.*$$\#0.11\#'
rc.gc.out: EXTRA_SED_ARG += -e '/vn2/s\#0\.67.*$$\#0.67\#'

# $(ER_TESTS:%.sh=%.out): GC_INCLUDES+=-i $(abs_top_srcdir)/include/analog.v
# $(EG_TESTS:%.sch=%.out): GC_INCLUDES+=-i $(abs_top_srcdir)/include/analog.v

rc.gc.out rc.2.gc.out: GC_INCLUDES+=-i $(abs_top_srcdir)/include/analog.v
switch.1.gc.out: GC_INCLUDES+=-i $(abs_top_srcdir)/include/switch.v
switch.1.gc.out: GNUCAP_FLAGS+=-a $(abs_top_builddir)/src/.libs/f_is.so

D_Latch.sch.out D_latch_recon.out: VLIB_FILES+= analog.v
eg15.sch.out eg15_recon.gc.out: VLIB_FILES+= analog.v
eg1a.sch.out eg1a_recon.gc.out: VLIB_FILES+= analog.v
eg1.sch.out eg1_recon.gc.out: VLIB_FILES+= analog.v
eg25.sch.out eg25_recon.gc.out: VLIB_FILES = 74.v linear.v analog.v
eg26.sch.out eg26_recon.gc.out: VLIB_FILES = connector.v analog.v
eg2b.sch.out eg2b_recon.gc.out: VLIB_FILES+= analog.v diode.v
eg2.sch.out eg2_recon.gc.out: VLIB_FILES+= analog.v
eg34.sch.out eg34_recon.gc.out: VLIB_FILES = analog.v
eg3.sch.out eg3_recon.gc.out: VLIB_FILES += transistor.v 74.v
eg42.sch.out eg42_recon.gc.out: VLIB_FILES = transistor.v linear.v switcap.v diode.v analog.v
eg43.sch.out eg43_recon.gc.out: VLIB_FILES += asic.v
eg4.sch.out eg4_recon.gc.out: VLIB_FILES += analog.v
eg5.sch.out eg5_recon.gc.out: VLIB_FILES += analog.v transistor.v connector.v

# vile hack. maybe should not wrap comments...?
$(ER_TESTS:%.sh=%.gc.out): EXTRA_SED_ARGS=-e '1,/^stashing /d' -e 's%^//v %v %' -e '/^\/\/.*/d'

#$(EG_TESTS:%.sch=%.out)
$(ER_TESTS:%.sh=%.gc.out): %.gc.out: %.gc
	-@echo "$(GNUCAP) $<"; $(GNUCAP_ENV) $(GNUCAP) $(GNUCAP_FLAGS) $(GC_INCLUDES) \
		$(VLIB_FILES:%=-i $(abs_top_srcdir)/include/%) < $< | \
		sed -e '/^default plugins/d' \
		    -e '/^lang_geda/d' $(EXTRA_SED_ARGS) | \
		grep -v ^@ > $@

$(EG_TESTS:%.sch=%.sch.out): EXTRA_SED_ARGS= | sed -n '/^module main/,$$p' | sed -e '/^parameter /d'

eg_tests: $(EG_TESTS:%.sch=%.log)
er_tests: $(ER_TESTS:%.sh=%.log)
gc_tests: $(GC_TESTS:%.gc=%.log)

OUTFILES = \
	$(SH_TESTS:%.sh=%.sch.out) \
	$(EG_TESTS:%=%.out) \
	$(ER_TESTS:%.sh=%.gc.out) \
	$(EX_TESTS:%.sh=%.out) \
	$(GC_TESTS:%=%.out)

LOGFILES = $(OUTFILES:%.out:%.log)

CLEANFILES = $(TESTS:%.gc:%.out) \
	$(OUTFILES)

clean-local:
	rm -rf ${EX_TESTS:%.sh=%}

$(GC_TESTS:%.gc=%.log): .P
$(GC_TESTS:%=%.out): .P

#	$(OUTFILES) $(LOGFILES)
$(EG_TESTS:%=%.out) \
$(EG_TESTS:%.sch=%.out) \
	$(EG_TESTS:%.sch=%.log) : .P

$(CUSTOM_TESTS:%.sh=%.log) : .P


$(OUTFILES) $(LOGFILES): .P

.P:
	@:

.PHONY: %.reg clean-examples .P

dist-hook:
	mkdir -p $(distdir)/symbols
	cp $(abs_srcdir)/symbols/*.sym $(distdir)/symbols

EXTRA_DIST = \
	${OUTFILES:%=ref/%} \
	CMOS_Inverter.sch \
	divide_by_two.sch \
	invtb.sch \
	switch.1.sch \
	D_Latch.sch \
	gc_log_compiler \
	sch_log_compiler \
	nets.sch \
	spice_foo.sp \
	dut.sch \
	auto_dut.1.sch \
	auto_top.1.sch \
	auto_dut.2.sch \
	auto_top.2.sch \
	auto_dut.3.sch \
	auto_top.3.sch \
	auto_dut.3a.sch \
	auto_dut.3b.sch \
	bogus.sch \
	gafrc \
	$(EG_TESTS) \
	$(EX_TESTS) \
	$(GC_TESTS) \
	$(SCHEMATICS)

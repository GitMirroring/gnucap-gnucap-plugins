GNUCAP=gnucap
GCENV=LD_LIBRARY_PATH=${LD_LIBRARY_PATH:%=%:}${CURDIR}/..

TESTS = \
	s_sens.0.gc \
	s_sens.1.gc \
	s_sens.2.gc \
	s_sens.error0.gc \
	d_acnoise.1.gc \
	s_sparam.2.gc \
	s_sparam.3.gc

LOGS = ${TESTS:%=%.log}
OUTS = ${TESTS:%=%.out}

check: ${LOGS}

${OUTS}: %.out: %
	${GCENV} ${GNUCAP} < $< | sed -e '1,/^default\ plugins/d' > $@

${LOGS}: %.log: %.out ref/%.out
	diff $*.out ref/$*.out > $@

.PHONY: ${OUTS}

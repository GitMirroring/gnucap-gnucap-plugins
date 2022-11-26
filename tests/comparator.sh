#!/bin/sh -x

what=comparator

export LD_LIBRARY_PATH=${PWD}/../src/.libs:${LD_LIBARY_PATH}

cp -r $srcdir/../examples/$what .
(cd $what; ln -s ../$srcdir/symbols)
chmod -R ug+w $what
cp -r $srcdir/../include/analog.v $what
(cd $what; gnucap transient.gc) | tail -n +20 > $what.out
cat $what/tr.out >> $what.out

diff $what.out $srcdir/ref/$what.out

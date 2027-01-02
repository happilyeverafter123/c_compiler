#!/bin/bash
assert() {
  expected="$1"
  input="$2"

  ./9cc "$input" >tmp.s
  cc -o tmp tmp.s
  ./tmp
  actual="$?"

  if [ "$actual" = "$expected" ]; then
    echo "$input => $actual"
  else
    echo "$input => $expected expected, but got $actual"
    exit 1
  fi
}

assert 0 "0;"
assert 42 "42;"
assert 22 "5+21-4;"
assert 41 " 12 + 34 - 5 ;"
assert 47 "5+6*7;"
assert 15 "5*(9-6);"
assert 4 "(3+5)/2;"
assert 15 "-3*-5;"
assert 20 "(-1*2)*(2*-5);"
assert 3 "a=3; a;"
assert 3 "foo=3; foo;"
assert 6 "foo=1; bar=2 + 3; foo+bar;"
assert 4 "return 4;"
assert 5 "foo=1; bar=4; return foo+bar;"

echo OK

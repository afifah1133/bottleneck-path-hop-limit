#!/bin/bash
# Regenerates tests/*.in and tests/*.out (run scripts/build.sh first).
cd "$(dirname "$0")/.."
mkdir -p tests
G=./bin/generator
# hand-made tests
printf '5 6 3\n1 2 4\n2 5 4\n1 3 2\n3 4 2\n4 5 2\n1 5 9\n' > tests/01.in
printf '5 6 2\n1 2 4\n2 5 4\n1 3 2\n3 4 2\n4 5 2\n1 5 9\n' > tests/02.in
printf '2 0 1\n' > tests/03.in
printf '2 1 1\n1 2 1000000000\n' > tests/04.in
printf '3 4 2\n1 2 5\n1 2 3\n2 3 7\n2 3 4\n' > tests/05.in
printf '4 3 2\n1 2 1\n2 3 1\n3 4 1\n' > tests/06.in
# small generated tests
$G 0 11 8 12 10 > tests/07.in
$G 0 12 10 20 1000000000 > tests/08.in
$G 1 13 12 20 100 > tests/09.in
$G 2 14 10 15 50 > tests/10.in
$G 3 15 9 14 7 > tests/11.in
$G 4 16 12 18 1000 > tests/12.in
$G 5 17 10 16 20 > tests/13.in
$G 6 18 10 14 30 > tests/14.in
# medium
$G 4 19 2000 4000 1000000000 > tests/15.in
$G 1 20 5000 8000 1000000000 > tests/16.in
# maximum size
$G 0 21 50000 200000 1000000000 > tests/17.in
$G 1 22 200000 200000 1000000000 199999 > tests/18.in
$G 1 23 100000 200000 1000000000 30 > tests/19.in
$G 4 24 150000 200000 1000000000 > tests/20.in
$G 4 25 199000 200000 1000000000 199000 > tests/21.in
$G 2 26 200000 200000 1000000000 > tests/22.in
$G 3 27 200000 200000 1000000000 > tests/23.in
$G 5 28 200000 200000 1000000000 > tests/24.in
$G 6 29 300 200000 1000000000 > tests/25.in
for f in tests/*.in; do
    ./bin/validator < $f || { echo "invalid: $f"; exit 1; }
    ./bin/solution < $f > ${f%.in}.out
done
echo "tests generated and validated"

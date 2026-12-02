now() { date +%s.%N; }
run() {
    s=$(now); printf "$1" | ./prog2 > /dev/null; e=$(now)
    echo "$e - $s" | bc -l | awk '{ printf "%.3f", $1 }'
}
N=${N:-200000}
echo "prime_count(1, $N):"
echo "  libimpl1 (наивный)   : $(run "1 1 $N\n") c"
echo "  libimpl2 (решето)    : $(run "0\n1 1 $N\n") c"

python3 -c "
import random
random.seed(1)
print('2', *[random.randint(-10**6, 10**6) for _ in range(${M:-20000})])" > /tmp/bench_sort.txt
cat /tmp/bench_sort.txt > /tmp/bench_a.txt
( echo 0; cat /tmp/bench_sort.txt ) > /tmp/bench_b.txt
echo "sort(${M:-20000} элементов):"
s=$(now); ./prog2 < /tmp/bench_a.txt >/dev/null; e=$(now)
echo "  libimpl1 (пузырёк)   : $(echo "$e - $s" | bc -l | awk '{ printf "%.3f", $1 }') c"
s=$(now); ./prog2 < /tmp/bench_b.txt >/dev/null; e=$(now)
echo "  libimpl2 (Хоар)      : $(echo "$e - $s" | bc -l | awk '{ printf "%.3f", $1 }') c"
rm -f /tmp/bench_*.txt

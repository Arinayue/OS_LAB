fail() { echo "FAIL: $1"; exit 1; }

[ -x ./prog1 ] && [ -x ./prog2 ] || fail "сначала выполните make"

echo "1. prog1: обе функции"
out=$(printf '1 10 20\n1 1 1\n1 1 100\n1 2 2\n1 1 1000\n2 5 3 1 4 2\n2 7\n2 -3 5 -3 0 9 -100\n' | ./prog1 2>&1)
exp=$(printf '4\n0\n25\n1\n168\n1 2 3 4 5\n7\n-100 -3 -3 0 5 9')
[ "$out" = "$exp" ] || fail "prog1: неверный вывод"

echo "2. prog2: переключение реализаций"
out=$(printf '1 1 1000\n2 9 8 7 6\n0\n1 1 1000\n2 9 8 7 6\n0\n1 90 100\n' | ./prog2 2>&1)
exp=$(printf '168\n6 7 8 9\nswitched to ./libimpl2.so\n168\n6 7 8 9\nswitched to ./libimpl1.so\n1')
[ "$out" = "$exp" ] || fail "prog2: неверный вывод"

echo "3. обе реализации и prog1 дают одинаковый результат на случайных данных"
python3 - > /tmp/lab4_in.txt <<'EOF'
import random
random.seed(4)
for _ in range(150):
    a = random.randint(1, 3000)
    print("1", a, a + random.randint(0, 3000))
    print("2", *[random.randint(-1000, 1000) for _ in range(random.randint(1, 60))])
EOF
./prog1 < /tmp/lab4_in.txt > /tmp/lab4_p1.txt
( cat /tmp/lab4_in.txt; echo 0; cat /tmp/lab4_in.txt ) | ./prog2 > /tmp/lab4_p2.txt
n=$(wc -l < /tmp/lab4_p1.txt)
head -n "$n" /tmp/lab4_p2.txt > /tmp/lab4_p2a.txt
tail -n "$n" /tmp/lab4_p2.txt > /tmp/lab4_p2b.txt
cmp -s /tmp/lab4_p1.txt /tmp/lab4_p2a.txt || fail "prog1 и libimpl1 различаются"
cmp -s /tmp/lab4_p1.txt /tmp/lab4_p2b.txt || fail "libimpl1 и libimpl2 различаются"

echo "4. сортировка: уже отсортированный, обратный и одинаковый массив"
python3 -c "
n = 3000
print('2', *range(n))
print('2', *range(n, 0, -1))
print('2', *([5] * n))" > /tmp/lab4_in2.txt
( cat /tmp/lab4_in2.txt; echo 0; cat /tmp/lab4_in2.txt ) | ./prog2 > /tmp/lab4_o2.txt
python3 - <<'EOF' || fail "сортировка"
lines = open('/tmp/lab4_o2.txt').read().split('\n')
sorted_ = [list(range(3000)), list(range(1, 3001)), [5] * 3000]
got = [l for l in lines if l and not l.startswith('switched')]
assert len(got) == 6
for i, g in enumerate(got):
    assert list(map(int, g.split())) == sorted_[i % 3]
EOF

echo "5. неверный ввод не завершает программы"
out=$(printf '1 5 3\n1 0 5\nabc\n2\n1 1\n3\n2 1 x\n1 10 20 30\n\n1 10 20\n0\n' | ./prog1 2>/dev/null)
[ "$out" = "4" ] || fail "prog1 после ошибок ввода"
out=$(printf '1 5 3\nabc\n0 1\n3\n1 10 20\n' | ./prog2 2>/dev/null)
[ "$out" = "4" ] || fail "prog2 после ошибок ввода"

echo "6. prog2 без второй библиотеки: переключение даёт ошибку, работа продолжается"
d=$(mktemp -d)
cp prog2 libimpl1.so "$d"/
out=$(cd "$d" && printf '1 10 20\n0\n1 10 20\n' | ./prog2 2>/dev/null)
[ "$out" = "$(printf '4\n4')" ] || fail "переключение при отсутствии libimpl2.so"
err=$(cd "$d" && printf '0\n' | ./prog2 2>&1 >/dev/null)
echo "$err" | grep -q 'libimpl2.so' || fail "нет сообщения об ошибке dlopen"

echo "7. prog2 без первой библиотеки: код возврата не 0"
rm -f "$d/libimpl1.so"
( cd "$d" && printf '1 10 20\n' | ./prog2 >/dev/null 2>&1 ) && fail "ожидался ненулевой код"
rm -rf "$d"

echo "8. prog2 не зависит от libimpl (нет в NEEDED), prog1 зависит"
readelf -d prog1 | grep NEEDED | grep -q libimpl1.so || fail "prog1 без NEEDED libimpl1.so"
readelf -d prog2 | grep NEEDED | grep -q libimpl && fail "у prog2 есть NEEDED libimpl"

rm -f /tmp/lab4_*.txt
echo PASS

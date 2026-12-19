#!/usr/bin/env bash
# Sprawdzarka kolokwiów (32 pkt).
#
#   ../check.sh .            # wszystkie zadania (uruchamiane z katalogu kolokwium)
#   ../check.sh . 2 4        # tylko zadania 2 i 4
#   ../check.sh -v . 2       # szczegóły: błędy kompilacji i wynik nieudanych testów
#   ./check.sh CPP_2026Z_K1_14-12  # z katalogu kolokwia/
#
# Punkty są zapisane w testach: każdy TEST_CASE w src/zadN.cpp ma tag [Xpkt],
# np. TEST_CASE("Licznik obrazów", "[zad1][2pkt]"). Suma tagów w kolokwium = 32.
# Każdy TEST_CASE uruchamiany jest w osobnym procesie, więc crash albo nieskończona
# pętla psuje tylko ten jeden test. Zadanie, które się nie kompiluje, daje 0 pkt.

TEST_TIMEOUT=${TEST_TIMEOUT:-5}

verbose=0
if [[ ${1:-} == -v ]]; then verbose=1; shift; fi

dir=${1:-}
if [[ -z $dir || ! -f $dir/CMakeLists.txt ]]; then
    echo "Użycie: $0 [-v] <katalog_kolokwium> [numery zadań...]"; exit 2
fi
shift
tasks=("$@")
[[ ${#tasks[@]} -eq 0 ]] && tasks=(1 2 3 4 5)

if [[ -t 1 ]]; then
    G=$'\e[32m'; R=$'\e[31m'; Y=$'\e[33m'; B=$'\e[1m'; D=$'\e[2m'; N=$'\e[0m'
else
    G= R= Y= B= D= N=
fi

add() { awk -v a="$1" -v b="$2" 'BEGIN{print a+b}'; }

build=$dir/build
if ! cmake -S "$dir" -B "$build" >/dev/null 2>"$build.cmake.log"; then
    cat "$build.cmake.log"; echo "${R}Konfiguracja CMake nie powiodła się.${N}"; exit 1
fi
rm -f "$build.cmake.log"

# Punkty zadania odczytujemy z tagów w źródle testów (działa też, gdy zadanie się nie kompiluje).
task_max() {
    grep -oE '\[[0-9]+(\.[0-9]+)?pkt\]' "$1" | tr -d '[]pkt' | awk '{s+=$1} END{print s+0}'
}

total=0
max=0

for t in "${tasks[@]}"; do
    target=zad$t
    src=$dir/src/$target.cpp
    echo
    if [[ ! -f $src ]]; then
        echo "${B}=== Zadanie $t ===${N}"; echo "  ${Y}brak testów ($src)${N}"; continue
    fi
    tmax=$(task_max "$src")
    max=$(add "$max" "$tmax")
    echo "${B}=== Zadanie $t ($tmax pkt) ===${N}"

    if ! log=$(cmake --build "$build" --target "$target" 2>&1); then
        echo "  ${R}nie kompiluje się -> 0/$tmax pkt${N}"
        if (( verbose )); then
            echo "$log" | grep -E 'error|note: ' | head -40 | sed 's/^/    /'
        else
            echo "$log" | grep -m3 'error' | sed 's/^/    /'
            echo "    ${D}($0 -v $dir $t pokaże więcej)${N}"
        fi
        continue
    fi

    exe=$build/$target
    # "--list-tests" wypisuje nazwę testu, a w kolejnej linii jego tagi.
    mapfile -t listing < <("$exe" --list-tests | sed -n 's/^  //p')
    pts=0
    for ((i = 0; i < ${#listing[@]}; i++)); do
        name=${listing[i]}
        [[ $name == \ * ]] && continue          # linia z tagami
        tags=${listing[i+1]:-}
        p=$(grep -oE '\[[0-9]+(\.[0-9]+)?pkt\]' <<<"$tags" | tr -d '[]pkt')
        p=${p:-0}
        out=$(timeout "$TEST_TIMEOUT" "$exe" "$name" 2>&1)
        code=$?
        if (( code == 0 )); then
            pts=$(add "$pts" "$p")
            echo "  ${G}✔${N} $name ${D}($p pkt)${N}"
        else
            if (( code == 124 )); then
                reason="przekroczono limit czasu ${TEST_TIMEOUT}s (nieskończona pętla?)"
            elif (( code > 128 )); then
                reason="program się wysypał (sygnał $((code - 128)): np. podwójne delete albo użycie zwolnionej pamięci)"
            else
                reason=$(grep -m1 -A1 -E 'FAILED:|with expansion:' <<<"$out" | tail -1 | sed 's/^ *//')
                [[ -z $reason ]] && reason="test nie przeszedł"
            fi
            echo "  ${R}✘${N} $name ${D}(0/$p pkt) — ${reason:0:140}${N}"
            if (( verbose )); then echo "$out" | head -40 | sed 's/^/      /'; fi
        fi
    done

    color=$R
    [[ $pts == "$tmax" ]] && color=$G
    awk -v p="$pts" 'BEGIN{exit !(p > 0)}' && [[ $pts != "$tmax" ]] && color=$Y
    echo "  ${color}$pts/$tmax pkt${N}"
    total=$(add "$total" "$pts")
done

echo
echo "${B}Razem: $total / $max pkt${N}"

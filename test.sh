gcc -o arbitrage arbitrage.c -lm

PASS=0
FAIL=0

# check "test adı" "beklenen yazı" programa verilecek değerler...
check() {
    name="$1"
    expected="$2"
    shift 2
    output=$(./arbitrage "$@")
    if echo "$output" | grep -qF "$expected"; then
        echo "PASS: $name"
        PASS=$((PASS + 1))
    else
        echo "FAIL: $name"
        FAIL=$((FAIL + 1))
    fi
}

check "Profitable example"       "Profit: (1684.08 TL)"                              100000 120 2.38 2.10 50.0 56.0 0.2 0.1 0.15
check "No profit example"        "NO ARBITRAGE"                                      100000 118 2.36 2.10 50.0 56.0 0.2 0.1 0.15
check "Buys on cheapest"         "Buy on: DB1"                                       100000 120 2.38 2.10 50.0 56.0 0.2 0.1 0.15
check "Sells on most expensive"  "Sell on: BIST"                                     100000 120 2.38 2.10 50.0 56.0 0.2 0.1 0.15
check "Shares bought"            "Shares bought: 849"                                100000 120 2.38 2.10 50.0 56.0 0.2 0.1 0.15
check "Negative total"           "Error: Total must be a positive number"            -5000  120 2.38 2.10 50.0 56.0 0.2 0.1 0.15
check "Fee too high"             "Error: fees must be between 0 and 100"             100000 120 2.38 2.10 50.0 56.0 0.2 0.1 150
check "Market Price"             "Error: prices must be positive"                    100000 0 2.38 2.10 50.0 56.0 0.2 0.1 0.15

echo
echo "Passed: $PASS   Failed: $FAIL"
[ "$FAIL" -eq 0 ]
URL="http://localhost:8080"
PASS=0
FAIL=0

gcc -o arbitrage arbitrage.c -lm

# Sunucuyu arka planda başlat, script bitince kapat
python server.py > server.log 2>&1 &
SERVER_PID=$!
trap 'kill $SERVER_PID 2>/dev/null' EXIT

# Sunucunun açılmasını bekle
sleep 2

# check "test adı" "aranacak yazı" "adres"
check() {
    name="$1"
    expected="$2"
    output=$(curl -s "$URL$3")
    if echo "$output" | grep -qF "$expected"; then
        echo "PASS: $name"
        PASS=$((PASS + 1))
    else
        echo "FAIL: $name"
        FAIL=$((FAIL + 1))
    fi
}

check "Home page loads" "Cross-Exchange Arbitrage Calculator" "/"
check "Profitable calculation" "ARBITRAGE OPPORTUNITY" "/calculate?amount=100000&bist=120&nyse=2.38&db1=2.10&usdtry=50&eurtry=56&bist_fee=0.2&nyse_fee=0.1&db1_fee=0.15"
check "No Profitable calculation" "NO ARBITRAGE" "/calculate?amount=100000&bist=118&nyse=2.36&db1=2.10&usdtry=50&eurtry=56&bist_fee=0.2&nyse_fee=0.1&db1_fee=0.15"
check "Missing Value" "missing value" "/calculate?amount=100000"

echo
echo "Passed: $PASS   Failed: $FAIL"
[ "$FAIL" -eq 0 ]
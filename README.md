# Cross-Exchange Arbitrage Calculator

## What arbitrage means and why we use it?
In trading and forex we use arbitrage in order to find the price differences between markets and by calculating the fees people profit or lose money(buying from a cheap place and selling in expensive one)

## What my program does
This program calculates the entries of the prices in the different markets, currency and fees and calculates our budget with the entry points that we used

1. It takes the 9 entries that we use
2. Turns the currency to TL (Turkish Lira)
3. Finds the cheapest and the most expensive market
4. Calculates the amount of product that we can buy including the fee
5. Calculates the Buy and Sell
6. In the end it says if its arbitrage or not

## Why BIST NYSE and Deutsche Börse
- **BIST** = I am familiar with the market itself because of that it was easy to calculate
- **NYSE** = It's one of the biggest markets in the world and some markets shape around it
- **Deutsche Börse** = I am currently living in Germany, because of that I found it useful

## How the calculation works
1. If we consider that we have 100.000 TL
2. We turn the currencies that we are gonna use to Turkish lira (120/119/117.60)
3. We are buying from the DB1 because it's the cheapest market for us to buy
4. We buy 849 products and we will have 7.84 TL left in our balance
5. We are selling in the BIST because it's the most expensive market for us to sell `849 * 120 = 101 880.00` (That's the Revenue)
6. We are calculating the Revenue after fees `101 880.00 × (1 − 0.002) = 101 676.24 TL`
7. And we are calculating the final amount `Final amount = 101 676.24 + 7.84 = 101 684.08 TL`
8. And we are calculating the profit we gained from the operation in this scenario it's 1684.08
9. And program says should we consider to do this arbitrage or not

## How to run it
1. Compile the program

```
gcc -o arbitrage arbitrage.c -lm
```

2. Then run it with 9 values:

```
./arbitrage 100000 120 2.38 2.10 50.0 56.0 0.2 0.1 0.15
```

3. The values must be given in this order:

| # | Value | Example |
|---|-------|---------|
| 1 | Total money (TL) | 100000 |
| 2 | BIST price (TL) | 120 |
| 3 | NYSE price (USD) | 2.38 |
| 4 | Deutsche Börse price (EUR) | 2.10 |
| 5 | USD/TRY rate | 50.0 |
| 6 | EUR/TRY rate | 56.0 |
| 7 | BIST fee (%) | 0.2 |
| 8 | NYSE fee (%) | 0.1 |
| 9 | Deutsche Börse fee (%) | 0.15 |

**FOR EXAMPLE**

```
Total: 100000.00
BIST price: 120.00
NYSE price: 2.38
DB1  price: 2.10
USD/TRY conversion: 50.00
EUR/TRY conversion: 56.00
BIST Fee: 0.20
NYSE Fee: 0.10
DB1 Fee: 0.15
BIST price in TL: 120.00
NYSE price in TL: 119.00
DB1 price in TL: 117.60
Buy on: DB1 (117.60 TL)
Sell on: BIST (120.00 TL)
Shares bought: 849
Money  spent: 99992.16
Amount remaining: 7.84
Revenue: (101880.00 TL)
After fee: (101676.24 TL)
Final Amount: (101684.08 TL)
Profit: (1684.08 TL)
ARBITRAGE OPPORTUNITY
```

## What happens when we give negative input
Program stops at the time when we give the input and gives an error and stops before calculating

For Example for -5000 it says:

```
Error: Total must be a positive number
```

## Tests
There are two test files: `test.sh` tests the c program and `test-web.sh` tests the web server

### For test.sh

Run it with:

```
bash test.sh
```

------------------------------------------------------------------------------------------

| Test | What it checks |
|------|----------------|
| Profitable example | With the example values the profit is 1684.08 TL |
| No profit example | When the prices are too close, the result is NO ARBITRAGE |
| Buys on cheapest | The program buys on the cheapest exchange (DB1) |
| Sells on most expensive | The program sells on the most expensive exchange (BIST) |
| Shares bought | Only whole shares are bought (849) |
| Negative total | A negative total gives an error message |
| Fee too high | A fee of 100% or more gives an error message |
| Market Price | A price of 0 gives an error message |

------------------------------------------------------------------------------------------

### For test-web.sh

```
bash test-web.sh
```

------------------------------------------------------------------------------------------

| Test | What it checks |
|------|----------------|
| Home page loads | The server shows the index.html page |
| Profitable calculation | The /calculate page returns ARBITRAGE OPPORTUNITY for the example |
| No profit calculation | The /calculate page returns NO ARBITRAGE when prices are too close |
| Missing value | The server gives an error when a value is missing |

------------------------------------------------------------------------------------------

## Docker
Why we used the docker?

1. We wanted this program to work in every device in the same way ---------> For example we have people who use linux, mac or windows in our class so we want all people to be able run our program
2. We used it for Kubernetes, by using Kubernetes we run the images that we had in the docker
3. In order to solve the "IT WAS WORKING IN MY COMPUTER"

------------------------------------------------------------------------------------------

### Docker with our program

Docker puts the program and everything it needs (Linux and gcc) into a container, so anyone can run it without installing gcc.
The Dockerfile uses the `gcc:13` image, copies `arbitrage.c` into the container and compiles it.

Build the image ------> `docker build -t arbitrage .`

Run it with the 9 values ------> `docker run --rm arbitrage 100000 120 2.38 2.10 50.0 56.0 0.2 0.1 0.15`

The image is also on Docker Hub, so Kubernetes can download it:

```
docker tag arbitrage erentkab/arbitrage:latest
docker push erentkab/arbitrage:latest
```

------------------------------------------------------------------------------------------

## Kubernetes

Kubernetes runs the Docker image from Docker Hub (`erentkab/arbitrage:latest`).
There are two files:

- **Job.yaml** runs the calculation one time and then stops.
- **CronJob.yaml** runs the calculation every 5 minutes (`*/5 * * * *`).
  This makes sense for arbitrage, because prices change all the time.

Run the Job:

```
kubectl apply -f Job.yaml
kubectl get jobs
kubectl logs job/arbitrage-job
```

Run the CronJob:

```
kubectl apply -f CronJob.yaml
kubectl get cronjob
kubectl get jobs
```

Stop the CronJob ------> `kubectl delete cronjob arbitrage-cronjob`

------------------------------------------------------------------------------------------

## Website

The website lets the user enter the 9 values in a form instead of using the terminal.

How it works:

```
index.html (form)  →  server.py  →  ./arbitrage <9 values>  →  result is shown on the page
```

1. The user fills in the form in `index.html` and presses **Calculate**.
2. JavaScript sends the values to `server.py` at `/calculate`.
3. `server.py` runs the C program with these values.
4. The output of the program is shown on the page.

`server.py` only uses the Python standard library, so nothing needs to be installed.

Run it:

```
gcc -o arbitrage arbitrage.c -lm
python server.py
```

Then open http://localhost:8080 in the browser.

The server can also be used directly ------> `http://localhost:8080/calculate?amount=100000&bist=120&nyse=2.38&db1=2.10&usdtry=50&eurtry=56&bist_fee=0.2&nyse_fee=0.1&db1_fee=0.15`

------------------------------------------------------------------------------------------

## GitHub Actions

There are two workflows. Both run automatically on every push to `main`.

- **ci.yml**
  1. Runs `test.sh` (C program tests).
  2. If the tests pass, builds the Docker image and runs it with the example values.
- **ci-website.yml**
  1. Installs Python.
  2. Runs `test-web.sh` (website tests).
  3. Shows the server log, even if a test fails.

The results can be seen in the **Actions** tab of the repository.

------------------------------------------------------------------------------------------

## Limitations

- Prices and exchange rates are entered by hand. The program does not get live market data.
- The fee for exchanging currencies is not included.
- Only whole shares can be bought (no fractional shares).
- It is assumed that a share bought on one exchange can be sold on another one right away.
- In real life, price differences like this disappear very quickly, so this is a learning tool, not a trading bot.

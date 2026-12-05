FROM gcc:13

WORKDIR /app

COPY arbitrage.c .

RUN gcc -o arbitrage arbitrage.c -lm

ENTRYPOINT ["./arbitrage"]
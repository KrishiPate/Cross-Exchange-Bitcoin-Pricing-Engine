# Cross Exchange Bitcoin Pricing Engine

**Author:** Krishi Patel  
**Language:** C++20  

---

## Architecture

This project follows a **Producer–Consumer** design.

### MDAdaptor (Producer)
- One thread per exchange
- Polls exchange every 2 seconds
- Pushes raw responses (`RawQuote`) into `quote_handler_queue_`

### DataManager (Aggregator)
- Runs on a separate thread
- Parses and normalizes raw quotes into `FatQuote`
- Pushes normalized quote into `algo_queue_`

### Algo (Consumer)
- Runs on main thread
- Reads `FatQuote`
- Calculates execution price for buying/selling 10 BTC

> Note: Queues used are lock-free (moodycamel) but not wait-free.

---

## Dependencies

- C++20
- Boost 1.90
- libcurl
- moodycamel ConcurrentQueue
- nlohmann/json

All dependencies should be present inside `VENDORS/`.

---

## Build

1. Open `MD.sln` in Visual Studio 2022
2. Select `x64`
3. Build (Debug or Release)

---

## Run

Prebuilt executables are available in `/bin`.

Run:

```
MDAdaptor_Release_x64.exe
```

or

```
MDAdaptor_Debug_x64.exe
```

> No command line arguments are supported.

---

## Sample Output

```
To buy 10 BTC: 69173.7
To sell 10 BTC: 68856.8

To buy 10 BTC: 69052.3
To sell 10 BTC: 68970.8

To buy 10 BTC: 69173.7
To sell 10 BTC: 68852.1

To buy 10 BTC: 69052.3
To sell 10 BTC: 68970.8

To buy 10 BTC: 69173.7
To sell 10 BTC: 68852.1

To buy 10 BTC: 69049.5
To sell 10 BTC: 68962.2

To buy 10 BTC: 69173.7
To sell 10 BTC: 68886.1

To buy 10 BTC: 69049.5
To sell 10 BTC: 68962.2
```

---
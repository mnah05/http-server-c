# http-server-c

A minimal HTTP server written in C using fork-per-request concurrency.

## Build

```
make
```

## Run

```
./server
```

## Routes

| Method | Path       | Description          |
|--------|------------|----------------------|
| GET    | `/`        | Home page            |
| POST   | `/submit`  | Echoes POST body     |

## Dependencies

None — uses only POSIX sockets.

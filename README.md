# ecc-lab

OOP elliptic-curve cryptography library with attack/defense demos.

## Build

```bash
# macOS (Homebrew)
brew install cmake ninja gmp boost openssl catch2 google-benchmark nlohmann-json spdlog qt
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=/opt/homebrew
cmake --build build
```

Targets: `ecc_core` (static lib), `ecc_cli`, `ecc_gui`, `ecc_tests`.

Options: `-DECC_BUILD_GUI=OFF`, `-DECC_BUILD_TESTS=OFF`, `-DECC_BUILD_BENCH=ON`.

## Run

```bash
./build/ecc_cli nonce-reuse          # nonce-reuse attack (recovers private key)
./build/ecc_cli invalid-curve        # invalid curve attack
./build/ecc_cli pohlig-hellman       # Pohlig-Hellman on smooth-order curve
./build/ecc_cli timing               # timing attack (naive vs ladder)
./build/ecc_gui                      # Qt 6 GUI (5 tabs)
./build/ecc_tests                    # run all 62 tests
```

## Architecture

```
src/core/
  bigint/     BigInt + BoostBackend/GmpBackend (bridge pattern)
  curves/     ICurve, Weierstrass/Montgomery/Edwards, Point, params, factory/registry
  strategies/ scalar-mul (DoubleAndAdd, MontgomeryLadder) + mod-reduction (Naive, Barrett)
  protocols/  ProtocolBase (template method), ECDH, ECDSA, Schnorr, state machine
  attacks/    AttackBase (template method), 4 attacks, Attacker, factory/registry/bundle, config builder
  defenses/   DefenseBase (template method), 4 defenses, Defender
  observers/  ObservableSubject, Log/Timing/Gui observers
  concurrency/ ThreadPool, ParallelRunner, BenchmarkRunner
  hash/       IHash, Sha256, Rfc6979
  random/     IRandom, SecureRandom
  patterns/   ICommand, CommandQueue, AttackCommand, DefenseCommand
  math/       Crt, Factorize
  wrappers/   IOpenSSLAdapter, OpenSSLAdapter
src/cli/      CliApp (one command per demo)
src/gui/      Qt 6 MVC: models, views (panels), controllers, worker thread
```

## Design patterns used

| Pattern | File(s) |
|---|---|
| Bridge | `bigint/BigInt.h`, `IBigIntBackend.h`, `BoostBackend.h` |
| Strategy | `strategies/IScalarMulStrategy.h`, `IModReductionStrategy.h` |
| Template Method | `attacks/AttackBase.h`, `defenses/DefenseBase.h`, `protocols/ProtocolBase.h` |
| Factory | `curves/CurveFactory.h`, `attacks/AttackFactory.h` |
| Registry | `curves/CurveRegistry.h`, `attacks/AttackRegistry.h` |
| Builder | `curves/CurveParamsBuilder.h`, `attacks/AttackConfigBuilder.h` |
| Observer | `observers/ObservableSubject.h`, `IObserver.h` |
| Command | `patterns/ICommand.h`, `CommandQueue.h`, `AttackCommand.h`, `DefenseCommand.h` |
| Composite | `attacks/AttackBundle.h` |
| State | `protocols/IProtocolState.h` |
| Adapter | `wrappers/IOpenSSLAdapter.h`, `OpenSSLAdapter.h` |

## Attack → Defense pairs

| Attack | Defense | Expected result |
|---|---|---|
| NonceReuse | DeterministicNonce (RFC 6979) | Attack fails |
| InvalidCurve | PointValidation | Point rejected |
| PohligHellman | StrongCurve (prime order) | Infeasible |
| Timing | ConstantTime (Montgomery ladder) | Flat timing |

## Tests

```bash
./build/ecc_tests                    # all 62 tests, 1347 assertions
./build/ecc_tests "[BigInt]"          # filter by tag
```

Test files: `test_bigint`, `test_curves`, `test_strategies`, `test_protocols`, `test_attacks`, `test_defenses`, `test_observers`, `test_concurrency`.

## External libraries

Boost.Multiprecision, OpenSSL, Catch2, Qt 6. (GMP backend is a stub; Boost backend is the default.)

## License

Educational project (OOP course).
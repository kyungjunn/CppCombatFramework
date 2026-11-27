# CppCombatFramework

게임 엔진에 의존하지 않는 C++20 RPG 전투 프레임워크 초기 구현입니다. 외부 라이브러리 없이 STL을 사용합니다.

## Build / Run
Requires CMake 3.20+ and a C++20 compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/CppCombatFramework
./build/pool_benchmark
```

Visual Studio multi-config builds place executables under build/Release.

## Design
- Entity: HP invariant, damage and healing; value semantics.
- Combat: defense, critical hit, seeded RNG and event queue; actual applied damage is reported.
- Skill: Strategy pattern with unique_ptr ownership and delta-time cooldown.
- AI: Idle / Chase / Attack / Dead FSM; distance is supplied externally.
- Inventory: unordered_map item counts, checked overflow and removal.
- Memory: fixed-capacity pool with O(1) free-list operations and generation handles.
- Tests: deterministic checks that remain active in Release.
- Benchmark: heap allocations versus fixed pool for repeated batches; no performance claims without measured results.

## Limitations / Next steps
Console simulation only; no rendering, movement, networking, status effects, equipment modifiers or observer subscriptions yet. EventQueue is a polling queue rather than an observer implementation. Pool is single-threaded; handles are valid only for their originating pool, and borrowed pointers must not outlive release. Benchmark includes container overhead and is illustrative, not an isolated allocator measurement.

This is an initial AI-assisted implementation; review and extend the code before presenting it as a personal portfolio.

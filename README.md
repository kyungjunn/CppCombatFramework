# CppCombatFramework

> 순수 C++20 RPG 전투 프레임워크 | 게임 클라이언트 코드 샘플

**엔진 독립 설계 · 객체 소유권 · 전투 로직 · 메모리 재사용 · 테스트**

[전체 소스코드](https://github.com/kyungjunn/CppCombatFramework) | 기준 소스: `536850f`

## 01. 프로젝트 개요

| 구분 | 내용 |
| --- | --- |
| 개발 목적 | 게임 클라이언트 핵심 로직의 엔진 독립 구현 |
| 기술 환경 | C++20 / STL / CMake 3.20 이상 |
| 실행 형태 | 콘솔 기반 전투 시뮬레이션 |
| 설계 범위 | 캐릭터 / 전투 / 스킬 / AI / 이벤트 / 인벤토리 / 메모리 |
| 검증 범위 | 단위 테스트 및 성능 비교 코드 작성 |
| 현재 단계 | 초기 구현 / 실제 빌드 및 측정 결과 미검증 |

### 핵심 설계 목표

- **확장성** : 스킬 효과와 공통 실행 로직 분리
- **안정성** : 체력 불변식 / 입력 검증 / 오래된 핸들 접근 제한
- **소유권** : RAII / unique_ptr / 값 기반 객체
- **성능** : 고정 용량 풀 / O(1) 슬롯 관리
- **검증 가능성** : 난수 시드 / 경과 시간 입력 / 독립 테스트

## 02. 전체 아키텍처

```mermaid
flowchart TD
    Main["main.cpp<br/>전투 시뮬레이션"]
    Skill["Skill<br/>스킬 전략"]
    AI["MonsterAI<br/>상태 전이"]
    Combat["Combat<br/>피해량 계산"]
    Character["Character<br/>스탯 및 체력"]
    Event["EventQueue<br/>전투 기록"]
    Output["콘솔 출력"]
    Main --> Skill
    Main --> AI
    Main --> Combat
    Main --> Character
    Skill --> Combat
    Skill --> Character
    AI --> Combat
    AI --> Character
    Combat --> Character
    Combat --> Event
    Main --> Event
    Event --> Output
```

| 계층 | 책임 | 구성 |
| --- | --- | --- |
| 실행 | 전투 순서 / 경과 시간 / 출력 | main.cpp |
| 게임 로직 | 공격 / 스킬 / 상태 전이 | Combat, Skill, MonsterAI |
| 도메인 | 스탯 / 체력 / 생존 | Character |
| 공통 기능 | 이벤트 전달 | EventQueue |
| 독립 모듈 | 아이템 수량 / 메모리 재사용 | Inventory, ObjectPool |
| 검증 | 기능 테스트 / 성능 비교 | Tests, Benchmarks |

인벤토리와 오브젝트 풀: 전투 루프와 미통합, 독립 테스트 및 벤치마크 대상으로 구성.

### 디렉터리

```text
Include/       # 공개 인터페이스, 템플릿 구현
  Core/        # 이벤트 큐, 몬스터 AI
  Entity/      # 캐릭터, 스탯
  Combat/      # 전투
  Skill/       # 스킬 전략
  Inventory/   # 아이템 수량
  Memory/      # 오브젝트 풀
Source/        # 비템플릿 모듈 구현
Tests/         # 기능 검증
Benchmarks/    # 할당 방식 비교
main.cpp       # 전투 시뮬레이션
CMakeLists.txt # 라이브러리 및 실행 대상
```

## 03. 코드 샘플 — 전투 및 상태 안정성

**설계 문제** : 피해량 초과 / 음수 체력 / 사망 객체 공격 / 출력 로직 결합

**설계 선택** : 계산과 상태 변경 분리 / 캡슐화 / 이벤트 큐

[Combat.cpp](Source/Combat/Combat.cpp) · [Character.cpp](Source/Entity/Character.cpp)

```cpp
// Character.cpp — 실제 코드 발췌
int Character::damage(int amount) noexcept {
    const int applied = std::clamp(amount, 0, hp_);
    hp_ -= applied;
    return applied;
}
```

```cpp
// Combat.cpp — 실제 코드 발췌
if (!source.alive() || !target.alive()) return 0;
const bool critical =
    std::bernoulli_distribution(critChance)(rng_);
long long raw = std::max(
    1LL, static_cast<long long>(source.stats().attack)
         + bonus - target.stats().defense);
if (critical) raw *= 2;
```

※ 가독성을 위한 줄바꿈 조정. 전체 구현은 소스 링크 참조.

| 처리 | 설계 근거 |
| --- | --- |
| HP 제한 | 0 ~ 최대 HP 범위 유지 |
| 실제 피해량 반환 | 초과 피해와 실제 체력 감소 구분 |
| long long 중간 연산 | int 범위 초과 위험 완화 |
| 치명타 확률 검증 | NaN / 무한대 / 범위 외 입력 거부 |
| 난수 시드 | 동일 환경에서 재현 가능한 테스트 |

피해량 계산: 최소 피해 1 → 치명타 2배 → int 상한 제한 → 현재 HP 제한.

### 이벤트 분리

[EventQueue.hpp](Include/Core/EventQueue.hpp)

```cpp
void publish(CombatEvent event) {
    events_.push_back(std::move(event));
}
[[nodiscard]] std::vector<CombatEvent> drain() {
    return std::exchange(events_, {});
}
```

- 생산자: Combat / 소비자: main.cpp
- 데이터: 공격자 / 대상 / 실제 피해량 / 치명타
- 선택 근거: 전투 로직과 콘솔 출력 분리
- 비용: 벡터 삽입 상각 O(1), 문자열 복사 및 재할당 비용 별도
- 제한: 폴링 기반 일괄 소비 / Observer 구독 미구현

## 04. 코드 샘플 — 스킬 확장 및 객체 소유권

**설계 문제** : 공격 방식 증가에 따른 분기 확대 / 소유권 불명확

**설계 선택** : Strategy Pattern / 합성 / 가상 함수 / RAII

[Skill.hpp](Include/Skill/Skill.hpp) · [Skill.cpp](Source/Skill/Skill.cpp)

```cpp
class SkillEffect {
public:
    virtual ~SkillEffect() = default;
    virtual void apply(Combat&, Character&, Character&) const = 0;
};
```

```cpp
bool Skill::cast(Combat& combat, Character& source,
                 Character& target) {
    if (!source.alive() || !target.alive() || remaining_ > 0)
        return false;
    effect_->apply(combat, source, target);
    remaining_ = cooldown_;
    return true;
}
```

```mermaid
classDiagram
    class SkillEffect {
        <<interface>>
        +apply()
    }
    class Skill {
        -cooldown
        -remaining
        +cast()
        +tick()
    }
    SkillEffect <|-- PowerStrike
    SkillEffect <|-- Recover
    Skill *-- SkillEffect : unique_ptr
```

| 요소 | 선택 근거 |
| --- | --- |
| SkillEffect | 효과별 구현 분리 / 가상 함수 호출 |
| Skill | 생존 조건 / 쿨다운 공통 처리 |
| unique_ptr | 단일 소유권 / 자동 해제 |
| 가상 소멸자 | 기반 클래스 포인터를 통한 안전한 소멸 |
| 경과 시간 입력 | 엔진 시간 API 의존성 제거 |

- 확장 방식: 새로운 SkillEffect 구현체 추가
- 제약: 공통 대상 생존 검사, 고정된 호출 인터페이스
- 개선 방향: 자기 대상 / 범위 대상 / 지속 효과별 사용 조건 분리

## 05. 코드 샘플 — 몬스터 AI

**설계 문제** : 상태별 행동 충돌 / 공격 빈도 제어

**설계 선택** : enum 기반 FSM / 우선순위 조건 / 공격 쿨다운

[MonsterAI.cpp](Source/Core/MonsterAI.cpp)

```cpp
if (!monster.alive()) state_ = State::Dead;
else if (!target.alive() || distance > 10)
    state_ = State::Idle;
else if (distance > 2) state_ = State::Chase;
else {
    state_ = State::Attack;
    if (cooldown_ == 0) {
        combat.hit(monster, target);
        cooldown_ = 1;
    }
}
```

| 상태 | 조건 |
| --- | --- |
| Dead | 몬스터 사망 |
| Idle | 대상 사망 또는 거리 10 초과 |
| Chase | 거리 2 초과, 10 이하 |
| Attack | 거리 2 이하, 양쪽 생존 |

- 상태 판단: 매 tick 1회 / 공격 간격 1초
- 선택 근거: 단순 상태 집합 / 외부 거리 입력 / 테스트 용이성
- 제한: 이동 및 탐색 미구현 / 큰 dt에서도 tick당 최대 1회 공격
- 개선 방향: 상태 진입·이탈 로직 분리 / 이동 및 타겟 탐색

## 06. 코드 샘플 — 오브젝트 풀 및 메모리 관리

**설계 문제** : 반복적인 힙 할당 / 슬롯 재사용 후 이전 핸들 접근

**설계 선택** : 고정 용량 저장소 / Free List / 세대 핸들

[ObjectPool.hpp](Include/Memory/ObjectPool.hpp)

```cpp
template<class... Args>
std::optional<Handle> acquire(Args&&... args) {
    if (!available_) return std::nullopt;
    auto index = free_[available_-1];
    auto& slot = slots_[index];
    slot.value.emplace(std::forward<Args>(args)...);
    --available_;
    return Handle{index,slot.generation};
}
```

```cpp
bool release(Handle h) {
    if (!get(h)) return false;
    auto& slot=slots_[h.index];
    slot.value.reset();
    ++slot.generation;
    free_[available_++]=h.index;
    return true;
}
```

| 구성 | 역할 |
| --- | --- |
| std::array | 고정 용량 슬롯 및 빈 인덱스 저장 |
| std::optional | 객체 생성·소멸 시점 제어 |
| Free List | 빈 슬롯 O(1) 선택 및 반환 |
| Handle | 인덱스 + 세대 번호 |
| Perfect Forwarding | 생성자 인자 전달 |
| 복사 금지 | 풀 복제 제한 |

### 슬롯 생명주기

```mermaid
flowchart LR
    A["빈 슬롯<br/>세대 1"] --> B["acquire<br/>객체 생성"]
    B --> C["release<br/>객체 소멸"]
    C --> D["빈 슬롯<br/>세대 2"]
    D --> E["재할당<br/>새 핸들"]
```

- 이전 세대 핸들: get()에서 거부
- 생성 실패: emplace 성공 후 available 감소
- 공간 복잡도: O(N) / 슬롯 관리 연산: O(1)
- 생성자·소멸자 및 내부 할당 비용: 객체 타입에 따라 별도
- 제한: 단일 스레드 / 고정 용량 / 풀 식별자 없음 / 반환 후 원시 포인터 무효
- 주의: 풀은 저장소를 재사용하며, 객체 타입 내부의 힙 할당까지 제거하지 않음

## 07. 자료구조 및 복잡도

| 모듈 | 자료구조 | 주요 연산 |
| --- | --- | --- |
| Character | 값 기반 스탯 | 피해 / 회복 O(1) |
| Inventory | unordered_map | 추가 / 삭제 / 조회 평균 O(1), 최악 O(n) |
| EventQueue | vector | 삽입 상각 O(1), 이벤트 순회 O(n) |
| ObjectPool | array + Free List | 초기화 O(N), 슬롯 관리 O(1) |

복잡도 기준: 객체 생성·소멸, 문자열 길이 및 해시 비용 별도.

[Inventory.cpp](Source/Inventory/Inventory.cpp) — 수량 부족 방지 / unsigned 오버플로 검증 / 0개 아이템 제거.

## 08. 검증 및 성능 평가

### 단위 테스트

[CombatTests.cpp](Tests/CombatTests.cpp)

| 검증 항목 | 기대 동작 |
| --- | --- |
| 피해량 / 치명타 | 15 / 30 |
| 전투 이벤트 | 공격 2회 → 이벤트 2개 |
| 회복 / 쿨다운 | HP 50 → 75 → 100, 재사용 제한 |
| AI | Idle / Chase / Attack / Dead |
| 사망 객체 | 공격 및 회복 제한 |
| 인벤토리 | 부족 수량 제거 실패 |
| 오브젝트 풀 | 용량 초과 / 중복 반환 / 이전 핸들 거부 |

- 검증 방식: check() 실패 시 예외 / Release에서도 활성
- 실행 결과: 미검증
- 추가 검증: 잘못된 입력 / 정수 경계 / 생성자 예외 / 풀 간 핸들 / Sanitizer

### 성능 벤치마크

[PoolBenchmark.cpp](Benchmarks/PoolBenchmark.cpp)

| 조건 | 설정 |
| --- | --- |
| 비교 대상 | make_unique 동적 할당 / ObjectPool |
| 반복 횟수 | 10,000회 |
| 배치 크기 | 256개 |
| 측정 시간 | steady_clock / 마이크로초 |
| 결과 소비 | 체크섬 출력 |
| 측정 결과 | 미측정 |

- 목적: 반복 생성·반환 작업의 전체 비용 비교
- 한계: 벡터 할당 비용 포함 / 풀 초기화 제외 / 단일 실행 / int 대상
- 개선 방향: 동일 조건 / 반복 측정 / 중앙값 / 별도 체크섬 검증 / 실제 게임 객체
- 성능 향상 수치: 측정 전 단정 금지

## 09. 빌드 및 실행

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/CppCombatFramework
./build/pool_benchmark
```

- 컴파일러: C++20 지원 환경
- Windows 다중 구성 빌드: build/Release 경로
- 빌드 대상: combat 라이브러리 / 실행 파일 / 테스트 / 벤치마크
- 시뮬레이션: Warrior vs Slime / 최대 20회 / 고정 1초 경과 입력 / 전투 로그

## 10. 구현 범위 및 개선 계획

| 구분 | 현재 | 개선 방향 |
| --- | --- | --- |
| 전투 | 단일 대상 / 즉시 피해 | 상태 이상 / 범위 공격 |
| 스킬 | 전략 객체 / 공통 쿨다운 | 대상별 사용 조건 |
| AI | 거리 기반 상태 판단 | 이동 / 탐색 |
| 이벤트 | 일괄 소비 | 구독 및 알림 |
| 인벤토리 | 수량 관리 | 장비 스탯 적용 |
| 메모리 | 독립 고정 용량 풀 | 실제 전투 객체 통합 |
| 검증 | 테스트 및 벤치마크 코드 | 빌드 / 실행 결과 / 측정 환경 기록 |

**개발 기록** : AI 보조 초기 구현. 개인 포트폴리오 제출 전 직접 코드 검토·수정 및 실행 검증 필요. 실제 장애 해결 이력 및 개인 기여 범위는 확인 후 기록.

---
전체 코드 및 변경 이력: [GitHub 저장소](https://github.com/kyungjunn/CppCombatFramework)

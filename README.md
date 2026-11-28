# CppCombatFramework

> 순수 C++ 기반 RPG 전투 프레임워크

## 프로젝트 개요

- **목표** : 게임 클라이언트 핵심 시스템 설계 및 구현
- **환경** : C++20 / STL / CMake 3.20+
- **방식** : 콘솔 기반 전투 시뮬레이션
- **설계** : 엔진 독립 / 모듈 분리 / 객체지향 / 확장성 / 메모리 관리
- **검증** : 단위 테스트 / 성능 벤치마크

## 전체 시스템 구조

```mermaid
flowchart TD
    Main["main.cpp · 전투 루프"]
    AI["MonsterAI · 상태 머신"]
    Skill["Skill · 스킬 및 쿨다운"]
    Combat["Combat · 데미지 계산"]
    Entity["Character · 스탯 및 체력"]
    Event["EventQueue · 전투 이벤트"]
    Log["콘솔 출력"]
    Inventory["Inventory · 아이템 관리"]
    Pool["ObjectPool · 객체 재사용"]
    Tests["단위 테스트"]
    Bench["성능 벤치마크"]

    Main --> AI
    Main --> Skill
    Main --> Combat
    Main --> Entity
    AI --> Combat
    Skill --> Combat
    Skill --> Entity
    Combat --> Entity
    Combat --> Event
    Event --> Log
    Tests -.-> Inventory
    Tests -.-> Pool
    Tests -.-> Combat
    Tests -.-> Skill
    Tests -.-> AI
    Bench --> Pool
```

- **전투 모듈** : 캐릭터 / 전투 / 스킬 / AI / 이벤트
- **독립 모듈** : 인벤토리 / 오브젝트 풀
- **검증 모듈** : 단위 테스트 / 성능 비교

## 디렉터리 구조

```text
CppCombatFramework/
├── Include/
│   ├── Core/          # 이벤트 큐, 몬스터 AI
│   ├── Entity/        # 캐릭터, 스탯
│   ├── Combat/        # 전투 계산
│   ├── Skill/         # 스킬 전략, 쿨다운
│   ├── Inventory/     # 아이템 수량 관리
│   └── Memory/        # 오브젝트 풀
├── Source/            # 모듈별 구현
│   ├── Core/
│   ├── Entity/
│   ├── Combat/
│   ├── Skill/
│   └── Inventory/
├── Tests/             # 단위 테스트
├── Benchmarks/        # 성능 측정
├── main.cpp           # 전투 시뮬레이션
├── CMakeLists.txt     # 빌드 설정
└── README.md
```

## 핵심 시스템 설계

| 모듈 | 책임 | 핵심 기술 |
| --- | --- | --- |
| Character | 체력 / 공격력 / 방어력 / 피해 / 회복 | 캡슐화 / 값 의미론 |
| Combat | 방어력 적용 / 치명타 / 실제 피해량 | 난수 시드 / 피해량 제한 |
| Skill | 강화 공격 / 회복 / 쿨다운 | Strategy Pattern / 다형성 / unique_ptr |
| MonsterAI | 대기 / 추격 / 공격 / 사망 | FSM / 거리 기반 상태 전이 |
| EventQueue | 전투 이벤트 저장 / 일괄 소비 | vector / 이벤트 큐 |
| Inventory | 아이템 추가 / 삭제 / 수량 조회 | unordered_map / 수량 검증 |
| ObjectPool | 고정 용량 / 슬롯 할당 / 반환 | Template / Free List / 세대 핸들 |
| Tests | 정상 동작 / 경계 조건 | 결정적 테스트 / Release 검증 |
| Benchmark | 힙 할당과 풀 재사용 비교 | chrono / 반복 배치 |

## 전투 처리 흐름

```mermaid
flowchart TD
    Start["전투 시작"] --> Check{"양쪽 생존?"}
    Check -- 아니오 --> End["전투 종료"]
    Check -- 예 --> Ready{"스킬 사용 가능?"}
    Ready -- 예 --> Cast["스킬 효과 적용"]
    Ready -- 아니오 --> Hit["일반 공격"]
    Cast --> AI["몬스터 AI 상태 판단 및 공격"]
    Hit --> AI
    AI --> Tick["스킬 쿨다운 갱신"]
    Tick --> Event["전투 이벤트 소비 및 출력"]
    Event --> Check
```

### 데미지 계산

- 기본 피해량 : max(1, 공격력 + 추가 피해 - 방어력)
- 치명타 : 기본 피해량 × 2
- 실제 피해량 : 대상의 현재 체력 범위 제한
- 사망 판정 : HP = 0
- 이벤트 : 공격자 / 대상 / 실제 피해량 / 치명타 여부

### 스킬 시스템

```mermaid
classDiagram
    class SkillEffect {
        <<interface>>
        +apply()
    }
    class PowerStrike
    class Recover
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

- 공격 방식 확장 : SkillEffect 구현체 추가
- 객체 소유권 : unique_ptr
- 쿨다운 : 경과 시간 기반 감소
- 사용 조건 : 생존 / 쿨다운 종료

### 몬스터 AI

| 상태 | 전이 조건 |
| --- | --- |
| Dead | 몬스터 사망 |
| Idle | 대상 사망 또는 거리 10 초과 |
| Chase | 거리 2 초과 ~ 10 이하 |
| Attack | 거리 2 이하 |

- 상태 우선순위 : 사망 → 대기 → 추격 → 공격
- 공격 주기 : 1초
- 추격 상태 : 상태 판정만 구현, 실제 이동 미구현

### 메모리 관리

- 고정 크기 슬롯 : std::array
- 객체 생명주기 : std::optional
- 빈 슬롯 관리 : Free List
- 할당 / 반환 : O(1) 슬롯 관리
- 세대 핸들 : 반환 후 이전 핸들 접근 방지
- 제한 : 단일 스레드 / 풀별 핸들 사용 / 반환 후 포인터 무효

## 테스트 및 성능 검증

| 구분 | 검증 항목 |
| --- | --- |
| 전투 | 피해량 / 치명타 / 이벤트 / 사망 |
| 스킬 | 회복 / 쿨다운 / 재사용 |
| AI | 상태 전이 / 공격 주기 |
| 인벤토리 | 수량 추가 / 부족 수량 제거 방지 |
| 오브젝트 풀 | 용량 초과 / 중복 반환 / 이전 핸들 무효화 |
| 벤치마크 | 동적 할당과 풀 재사용 시간 / 체크섬 |

- 측정 결과 : 미확정
- 빌드 및 테스트 실행 : 검증 예정
- 벤치마크 범위 : 컨테이너 비용 포함, 할당기 단독 비교 아님

## 빌드 및 실행

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/CppCombatFramework
./build/pool_benchmark
```

- Windows Visual Studio : build/Release 경로의 실행 파일 사용

## 확장 계획

- [x] 캐릭터 및 스탯
- [x] 전투 및 이벤트 큐
- [x] 스킬 및 쿨다운
- [x] 몬스터 상태 머신
- [x] 인벤토리
- [x] 오브젝트 풀
- [x] 테스트 및 벤치마크 코드
- [ ] 실제 빌드 및 테스트 검증
- [ ] 상태 이상 및 지속 효과
- [ ] 장비 스탯 적용
- [ ] 이벤트 구독 및 알림
- [ ] 이동 및 타겟 탐색
- [ ] 성능 측정 결과 정리

## 개발 참고

- AI 보조 초기 구현 / 코드 검토 및 직접 개선 필요

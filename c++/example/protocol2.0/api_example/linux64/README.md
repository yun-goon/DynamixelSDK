# Dynamixel API Test Example for Linux64

이 예제는 Dynamixel SDK의 기존 API와 새로운 Dynamixel API를 모두 테스트할 수 있는 포괄적인 테스트 프로그램입니다.

## 기능

### 1. Original SDK API 테스트
- 기본적인 Dynamixel 제어 기능
- Ping, 토크 제어, 위치 제어, LED 제어

### 2. New Dynamixel API 테스트  
- 객체 지향적 접근 방식
- 자동 모터 스캔 기능
- Result<T, E> 패턴을 사용한 에러 처리
- 고급 모터 제어 기능

### 3. 비교 테스트
- 두 API의 동작을 비교할 수 있는 기능

## 빌드 요구사항

- C++17 호환 컴파일러
- Dynamixel SDK 라이브러리

## 빌드 방법

1. Dynamixel SDK 라이브러리 빌드:
```bash
cd ../../../../build/linux64
make
```

2. 예제 빌드:
```bash
make
```

## 실행 방법

```bash
./dynamixel_api_test
```

## 테스트 결과

프로그램 실행 시 다음과 같은 메뉴가 표시됩니다:
- 1: Original SDK API 테스트
- 2: New Dynamixel API 테스트  
- 3: 두 API 모두 테스트
- 0: 종료

## 확인된 기능

✅ **Original SDK API:**
- 포트 연결 및 통신
- 모터 Ping
- 토크 활성화/비활성화
- 위치 제어
- LED 제어

✅ **New Dynamixel API:**
- Connector 초기화
- Motor 객체 생성 및 연결
- 고급 에러 처리
- 자동 모터 스캔 (ID 범위 내 모든 모터 검색)
- 모델명 및 모델 번호 자동 인식

## 주의사항

- USB 포트 권한이 필요할 수 있습니다: `sudo chmod 666 /dev/ttyUSB0`
- 모터 ID는 기본적으로 1로 설정되어 있습니다
- 보드레이트는 1000000으로 설정되어 있습니다

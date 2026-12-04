# irr

[English](README.md)

## Krippendorff’s alpha · 1차 최적화

- 평가자 쌍마다 범주를 다시 검색하던 R 반복을, 범주 인덱스를 한 번 계산한 뒤 C에서 일치 행렬을 누적하는 방식으로 바꿨습니다.
- 대상과 평가자 쌍의 순회 순서, 결측값 처리, 가중치와 대칭 행렬 갱신은 기존과 같습니다.
- 평가자 24명 × 대상 3,000개, 결측 12%의 interval 사례에서 2,390.6ms가 8.29ms로 줄었습니다.

## 설치 및 실행

```sh
git clone --branch kripp-alpha-native https://github.com/ACORN0415/irr.git
cd irr
R CMD INSTALL .
```

`irr::kripp.alpha(x, method = "ordinal")`처럼 기존 함수로 호출합니다.

## 원본과 수정본 비교

Ryzen 5 5600과 R 4.1.2에서 동일한 입력을 별도의 R 프로세스로 실행했습니다. 합성 데이터 시드는 `20261203`이며, 워밍업 1회 후 3회 실행 시간의 중앙값을 밀리초 단위로 기록했습니다. 열 이름의 숫자는 작업자 수입니다. 데이터셋 표기는 영문 문서와 동일합니다.

| 입력 | 원본 1 | 수정본 1 | 결과 |
| --- | ---: | ---: | --- |
| diagnoses, categorical clinician ratings | 3.368 | 0.612 | 일치 |
| 12 raters x 1200 subjects, five scores, 5% NA | 234.54 | 2.237 | 일치 |
| 24 raters x 3000 subjects, integer scores, 12% NA | 2,390.62 | 8.292 | 일치 |

반환값, 속성, 경고를 비교했습니다. 수치가 정확히 일치하지 않는 경우에는 상대 허용 오차 `1e-12` 이내인지 확인했습니다.

## 확장 최적화

단위 가중치의 일치 행렬 계산에 범주별 개수를 재사용합니다. 순서형 불일치 계산의 시간 복잡도는 범주 수의 제곱입니다. 180개 범주에서 결과가 일치했고 76.6ms에서 1.41ms로 줄었습니다.

[전체 프로젝트의 확장 벤치마크](https://github.com/ACORN0415/r-package-performance/blob/main/README.ko.md#확장-검증)

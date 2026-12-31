# Surface Dimensions 0.1.2

Unreal Engine용 표면 치수 표시 블록입니다. 박스를 배치하면 면 중앙에 `2 M`처럼 실제 치수를 표시합니다. 이동·회전·스케일 변경에 따라 글자 위치와 수치가 갱신됩니다. 카메라를 따라 도는 빌보드나 화면 오버레이가 아니라 면에 정렬된 Text Render입니다.

## 설치 및 사용

1. 배포 ZIP의 `SurfaceDimensions` 폴더를 프로젝트의 `Plugins` 폴더에 복사합니다. 같은 이름의 기존 플러그인이 있으면 먼저 별도로 백업합니다.
2. 에디터를 다시 열어 `Edit > Plugins`에서 `Surface Dimensions`를 활성화합니다. 바이너리는 정확히 일치하는 Unreal 버전에 사용합니다. 소스 배포본은 C++ 빌드 도구가 필요합니다.
3. `Place Actors(액터 배치) > 프로토타이핑` 카테고리의 `Surface Dimension Block`을 레벨로 끌어놓습니다. 검색이나 `Content Browser > C++ Classes > SurfaceDimensions > SurfaceDimensionBlock`에서도 찾을 수 있습니다.
4. `Dimensions Cm`으로 크기를 입력하거나 액터의 스케일 도구(`R`)로 크기를 바꿉니다. 기본 박스는 100 x 100 x 200 cm이며 바닥 중앙이 피벗입니다.
5. 기본 `Longest Face Edge` 모드는 각 면에서 긴 변의 길이를 표시합니다. `Face Dimensions`는 면의 가로 x 세로, `Block Height`는 모든 면에 박스의 로컬 Z축 길이를 표시합니다.

## 조절 항목

- 단위: m, cm, ft. 내부 계산은 항상 cm입니다.
- 소수점: 최대 0–4자리. 필요 없는 끝자리 0은 표시하지 않습니다.
- 글자 색·최대 높이·면 채움 비율·표면 간격, 각 옆면 및 위/아래 표시.
- 글자는 면 안에 들어오도록 자동 축소되며, 비균일 스케일이나 미러링 때문에 글자가 늘어나거나 뒤집히지 않습니다.
- `Show Labels In Game` 기본값은 꺼짐입니다. 플레이 중에도 보려면 켭니다.
- 플레이 중 크기를 계속 바꾸는 경우 `Update At Runtime`도 켭니다. 일반 게임에서는 틱을 끕니다. 에디터에서는 변경 이벤트와 보조 틱으로 갱신합니다.
- Blueprint/스크립트에서 설정을 바꾼 뒤 `Refresh Dimensions`를 호출할 수 있습니다.
- 박스 머티리얼은 `Block Mesh` 컴포넌트의 Materials에서 자유롭게 바꿉니다. 선택적 폰트는 Unreal Text Render에 맞는 offline 폰트를 사용합니다.
- 기본 어두운 격자는 플러그인에 포함한 원본 프로시저럴 Unlit 머티리얼입니다. 텍스처가 없고 월드 간격은 20 cm입니다. 머티리얼 인스턴스로 `GridSizeCm`, `GridLineFraction`, `BaseColor`, `GridColor`를 조절할 수 있습니다.

![2 M 블록을 3 M로 늘린 뒤 실제 UE 렌더 캡처](Docs/after.png)

[변경 전](Docs/before.png)과 [변경 후](Docs/after.png)는 같은 카메라의 실제 UE 렌더 이미지입니다. 왼쪽 블록의 액터 Z 스케일만 1에서 1.5로 변경했습니다. 캡처에서는 Game View에 보이도록 글자 표시를 명시적으로 켰습니다.

## 범위와 제한

- 전용 프로토타이핑 박스 액터가 첫 버전의 대상입니다. 기존 임의 액터 전체에 자동으로 붙는 도구는 아닙니다.
- 여섯 로컬 경계 면에 표시합니다. 곡면·오목한 메시의 실제 표면을 추적하거나 CAD 수준의 표면 치수를 측정하지 않습니다. `Block Mesh` 교체는 직육면체 메시를 전제로 합니다.
- 표시하는 치수는 메시 로컬 축을 따라 스케일이 적용된 길이입니다. 월드 AABB 크기와 다르므로 회전해도 수치가 부풀지 않습니다. `Block Height`는 월드 수직 높이가 아닙니다.
- 배치된 다른 물체가 글자를 가리면 정상적으로 가려집니다. 벽을 뚫어 항상 표시하는 기능은 없습니다.
- 아주 얇은 면에서는 글자가 작아집니다. 필요하면 해당 면의 표시를 끄거나 표시 모드를 바꿉니다.
- 에디터의 Undo/Redo·복제·저장 후 재열기, CPU 기하 검사 및 실제 렌더 캡처는 배포 검증 기록에서 구분합니다.
- UE 5.9.0 (CL 61469031) / Windows x64. 0.1.1: UE 5.8.3. 다른 버전은 별도 빌드 및 검증 필요.
- GitHub 공개 베타입니다. Fab 인증 또는 모든 플랫폼 지원을 보장하지 않습니다.

## 소스 및 배포

원본 소스와 동봉한 격자 머티리얼은 MIT 라이선스입니다. Engine의 Cube, 기본 Text Render 폰트 및 텍스트 머티리얼을 경로로 참조하며 Epic 원본 에셋이나 다른 Fab 제품은 포함하지 않습니다. 호스트 프로젝트, 캐시, 디버그 심볼 및 개인 로그는 배포 ZIP에 넣지 않습니다.

플러그인 액터를 사용한 레벨은 이 플러그인에 의존합니다. 플러그인을 제거하려면 먼저 해당 액터를 제거하거나 일반 메시로 대체하고 저장해야 합니다.

검증 범위와 원본 에셋 출처는 [검증 기록](Docs/VALIDATION.ko.md)을 참고하세요. Source ZIP에는 소스와 원본 머티리얼이, Win64 ZIP에는 Editor DLL 및 UAT 게임 빌드용 사전 컴파일 오브젝트도 들어 있습니다. 각 ZIP의 MANIFEST.json에 파일별 SHA-256 목록을 넣었습니다.


UE 5.9 릴리즈 검증: [Validation](Docs/VALIDATION-UE5.9.md).

[GitHub Releases](https://github.com/fairypark/unreal-surface-dimensions/releases): UE 5.9.0 BuildId 61469031 / Win64. 다른 빌드는 Source ZIP으로 다시 컴파일하세요.

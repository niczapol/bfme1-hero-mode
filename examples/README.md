# Hero Mode · Controller example

[English](#english) · [Русский](#русский) · [Windows ZIP](https://github.com/niczapol/bfme1-hero-mode/releases/download/preview-7c2.1/HeroMode-Controller-Windows.zip)

## English

The console example runs the movement, camera and mouse input functions from Hero Mode. It places a wall behind the hero. The first argument turns the camera in degrees, the second sets the distance to the wall in game units.

Extract the Windows ZIP, open PowerShell in the extracted folder and try these commands.

```powershell
.\controller.exe 0 40
.\controller.exe 90 120
.\test_camera_arm.exe
```

With a wall 40 units away, the camera stops at 34. The camera volume takes 2 units and the clearance adds 4. With the wall at 120, the camera reaches its requested distance of 85. Turning the view changes the direction of diagonal movement. The last line shows how a click is routed while aiming an ability.

## Русский

Консольный пример использует код движения, камеры и обработки нажатий из Hero Mode. За героем расположена стена. Первый параметр задаёт угол поворота камеры в градусах, второй — расстояние до стены в игровых единицах.

Распакуйте ZIP, откройте PowerShell в этой папке и выполните команды выше. При расстоянии до стены 40 камера останавливается на 34. Две единицы занимает объём камеры, ещё четыре остаются в запасе. При расстоянии 120 камера отходит на все 85 единиц. Поворот камеры меняет направление движения по диагонали. Последняя строка показывает, кто получает нажатие мыши при выборе цели для способности.

## Build from source · Сборка из корня проекта

```sh
c++ -std=c++17 -O2 -Isrc examples/controller.cpp -o controller
c++ -std=c++17 -O2 -Isrc tests/test_camera_arm.cpp -o test_camera_arm
```

[Camera](../src/hero_camera_arm.h) · [Movement](../src/hero_math.h) · [Input](../src/hero_input_routing.h) · [Tests](../tests/test_camera_arm.cpp)

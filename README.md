# Графический калькулятор

## Содержание
- [Описание](#описание)
- [Зависимости](#зависимости)
- [Сборка](#сборка)


# Описание
Программа представляет из себя простой графический калькулятор, который способен отображать различные графики от элементарных функций и их суперпозиций:
- степенная функция вида x^n
- sin(x), cos(x), tan(x)
- log(x)
- exp(x)

Также программа поддерживает:
- отображение сразу нескольких графиков в одной системе координат
- построение графика по точкам из файла
- измение цвета графиков и самой координатной сетки


# Зависимости
```
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install -y \
    qt5-default \
    qtbase5-dev \
    qtbase5-dev-tools \
    qt5-qmake \
    libqt5widgets5 \
    libqt5core5a \
    libqt5gui5 \
    libqt5qml5 \
    libqt5qml-dev \
    qml-module-qtqml-models2

# Fedora/RHEL
sudo dnf install qt5-qtbase-devel qt5-qtdeclarative-devel

# Arch Linux
sudo pacman -S qt5-base qt5-declarative

# macOS (Homebrew)
brew install qt5
```


## Сборка
Создадим отдельную директорию для сборки:

```
mkdir build && cd build
```

Воспользуемся системой сборки QT:
```
qmake ..
make
```

Запуск:
```
./grcalc
```
# Bandit

**A custom GUI framework written in C, featuring Rogue — an immediate-mode GUI library inspired by Dear ImGui.**

Bandit is a personal project in which I experimented with building a GUI framework from scratch. Its main component, **Rogue**, is an immediate-mode GUI library designed around the idea that an interface should be described again every frame through a simple API.

Rather than manually creating and managing individual UI elements, developers describe their interface using function calls. Rogue takes care of maintaining widget state, calculating layouts, handling user interaction and rendering the resulting interface.

The project was built to explore GUI architecture, immediate-mode interfaces, custom layout systems and low-level graphics programming.

## Rogue

Rogue is the central part of Bandit. It provides an immediate-mode API for defining graphical user interfaces.

The interface is described every frame using nested function calls:

```c
void renderUI()
{
    rogue_begin(rogue);

    rogue_Window_begin(1);

    rogue_Panel_begin();

    rogue_Label("Hello, Rogue!");

    rogue_HBox_begin();

    rogue_Button_begin();
        rogue_Label("Click me");
    rogue_Button_end();

    rogue_Toggle_R(&enabled);

    rogue_Box_end();

    rogue_Panel_end();

    rogue_Window_end();

    rogue_end();
}
```

The API is intentionally simple: function calls describe the structure of the interface, while Rogue handles the underlying widget management and rendering.

### Immediate-Mode Architecture

Although the interface is defined again every frame, Rogue maintains internal state between frames.

It achieves this through an internal widget tree and node pool:

- Widgets are declared through API calls every frame.
- Internal nodes are reused between frames.
- Widget state, such as toggle values and interaction state, is retained.
- The widget tree is used to calculate layouts and determine rendering positions.
- Input is processed to handle interactions with individual widgets.

This combines the simplicity of an immediate-mode API with an internal data structure that allows widgets to retain state.

### Layout System

Rogue includes a custom layout engine that calculates the position and dimensions of widgets based on their parent containers and associated styles.

It supports:

- Horizontal and vertical layouts.
- Nested containers.
- Automatic sizing and growing elements.
- Fixed pixel dimensions.
- Relative and window-percentage sizing.
- Padding and spacing.
- Different child alignment and arrangement modes.
- Scrollable containers.

Layouts can be customized through the `rogue_Style` structure, allowing control over sizing, direction, padding, spacing and arrangement.

### Widgets

Rogue currently implements several built-in widgets:

| Widget | Description |
|---|---|
| Panel | Container with a background and border |
| HBox / VBox | Horizontal and vertical layout containers |
| Label | Text rendering |
| Button | Interactive button |
| Slider | Horizontal and vertical value sliders |
| Checkbox | Boolean input |
| Toggle | Switch-style boolean input |
| Scroll | Horizontal and vertical scrolling containers |
| Canvas | Custom drawing area |
| Rectangle | Colored rectangle |
| Space | Flexible layout spacing |

The Canvas widget also allows custom drawing callbacks, with support for drawing rectangles and circles.

## Rendering

Bandit includes a custom OpenGL-based rendering implementation used by Rogue.

The renderer handles graphical primitives and text through separate rendering queues and shader programs.

Some of its components include:

- Custom rectangle and text shaders.
- Instanced mesh rendering.
- Rendering queues for graphical primitives and text.
- A bitmap font and texture-based text rendering.
- Depth-based ordering of rendered elements.

Rogue uses this rendering infrastructure to draw widgets and their contents.

## Window Management

Rogue also provides its own basic window management system.

Windows are identified by unique IDs and maintain their own widget trees. The system supports:

- Multiple GUI windows.
- Window dragging.
- Window resizing.
- Window focus and ordering.
- Independent widget layouts per window.

Window management is part of Rogue's infrastructure rather than the main focus of the project.

## Technology Stack

- **C11** – Core implementation.
- **OpenGL** – Graphics rendering.
- **GLFW** – Window creation, input and event handling.
- **cglm** – Mathematics and vector operations.
- **CMake** – Build configuration.
- **GLAD** – OpenGL function loading.

## Building

### Requirements

- C compiler supporting C11.
- CMake 3.16 or newer.
- Ninja.
- GLFW.
- cglm.

The project uses CMake's `find_package` to locate GLFW and cglm.

### Windows

The repository includes batch scripts for configuring, building and running the project.

Configure a release build:

```bat
preset.bat
```

Build the project:

```bat
build.bat
```

Run the application:

```bat
run.bat
```

The included CMake presets currently reference a local vcpkg installation at `C:/dev/vcpkg`, so the toolchain path may need to be adjusted for other environments.

## Project Structure

```text
Bandit/
│
├── src/
│   ├── rogue/
│   │   ├── widget/
│   │   │   ├── box.h
│   │   │   ├── button.h
│   │   │   ├── canvas.h
│   │   │   ├── checkbox.h
│   │   │   ├── label.h
│   │   │   ├── panel.h
│   │   │   ├── rect.h
│   │   │   ├── scroll.h
│   │   │   ├── slider.h
│   │   │   └── toggle.h
│   │   │
│   │   ├── shader/
│   │   ├── font/
│   │   ├── rogue.c
│   │   ├── rogue.h
│   │   └── internal.h
│   │
│   ├── shader/
│   ├── arena.c
│   ├── renderer.c
│   ├── window.c
│   └── main.c
│
├── assets/
├── CMakeLists.txt
├── CMakePresets.json
└── TODO
```

## Project Status

Bandit is an experimental personal project and is no longer actively maintained.

Rogue reached a functional state with a working immediate-mode API, widget system, layout engine and custom rendering implementation. However, development was discontinued before the library was fully polished.

Some planned features, such as text input and further cleanup of the rendering system, remain unfinished.

The repository remains public as a demonstration of my work exploring GUI library design and low-level graphics programming.


## License

Bandit is licensed under the [MIT License](LICENSE).

You are free to use, modify, distribute, and include this project in commercial applications, provided that the original copyright notice and license are included.

## Super Simple Demo Compositor

Super simple Demo Compositor to understand the flow. Simply opens one window, creates a few demo surfaces, and renders them with a very simple pipeline using GLFW + GLEW + OpenGL.

### Features
- **Single window** via `GLFW`
- **Basic renderer** via `OpenGL` + `GLEW`
- **Minimal compositor** that stores `Surface` objects and updates them
- **Demo scene**: a few overlapping translucent rectangles

### Minimal overview
1. **Setup and Init**
    - **Window and Surface Mgmt**
      - Window Creation: create a single main window (`1280x720`) via GLFW
      - Graphics Context: initialize OpenGL context and GLEW
      - Surface: the compositor holds a small list of `Surface` objects
    - **Swapchain Configuration**
      - Uses GLFW’s default double buffering; presentation is `glfwSwapBuffers`

2. **Main Loop**
    - **Event Handling/Polling**
      - Polls events each frame; no advanced window mgmt
    - **Compositor Update Logic**
      - Updates state per frame (`dt`), no scene graph or complex scheduling
    - **Rendering**
      - `renderer_begin_frame()` → draw each `Surface` → `renderer_end_frame()`
    - **Presentation and Swapchain**
      - Buffer swap happens at end of the frame (via window layer)

---

### Notes / Limitations
- No real scene management, input routing, or window tiling
- No Wayland/X11 compositor protocols
- No complex composition operators - just simple blending of quads


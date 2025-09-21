OpenGL Venture
📖 About

I’m an aspiring student with a passion for computer graphics.
Currently enrolled in a BSc Mathematics (1st year), and programming is my hobby.

This repository is my personal OpenGL learning journey — starting from the basics of creating a window to building more advanced rendering features.

✨ Current Features

Window creation using GLFW (OpenGL 4.6 core profile).

GLAD integration for OpenGL function loading.

Dear ImGui integration (GLFW + OpenGL3 backend).

Basic rendering loop with input handling (ESC to close).

Settings window via ImGui:

Background color picker.

Resolution sliders (Width: 800–1920, Height: 600–1080).

Apply Resolution button (updates GLFW window + OpenGL viewport).

Framebuffer callback to handle window resizing dynamically.

Proper cleanup of ImGui and GLFW on exit.

🚀 Roadmap

✅ Basic window + rendering loop.

✅ ImGui integration with interactive settings.

⬜ First shader program + draw triangle.

⬜ Vertex buffers and index buffers.

⬜ Texture loading + rendering.

⬜ Simple 2D/3D scene setup.

⬜ Camera movement + controls.

🔧 Getting Started
Prerequisites

GLFW

GLAD

Dear ImGui

Build Instructions

Clone the repository:

git clone https://github.com/lindo2006/OpenGL-Venture.git
cd OpenGL-Venture/Projects/01-First_Window


Build with g++ (adjust paths if needed):

g++ -g -std=c++17 -Iinclude -Llib src/*.cpp src/glad.c -lglfw3dll -o main.exe


Run the program:

./main.exe

🎯 Why this Repository?

This project isn’t just about building with OpenGL — it’s a log of progress.
I’m documenting each step I take while learning graphics programming, balancing it with my Mathematics degree.

✍️ Work in progress. Follow along as I continue exploring OpenGL.

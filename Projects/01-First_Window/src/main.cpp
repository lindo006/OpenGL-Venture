#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

using namespace std;

//Function prototypes
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void ProcessInput(GLFWwindow *window);

struct Color
{
    float r, g, b;
};

struct Resolution
{
    int width, height;
};

struct Settings
{
    Color backgroundColor;
    Resolution resolution;
};

//Global variables
Settings settings = {
    {0.0f, 0.0f, 0.0f},  // Background color
    {800, 600}           // Resolution
};

int main()
{
    //Initialize the GLFW library#
    if (!glfwInit())
    {
        cout << "Failed to initialize GLFW" << endl;
        return -1;
    }
    //Create the OpenGL context#
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //Create a windowed mode window#
    GLFWwindow* window = glfwCreateWindow(settings.resolution.width, settings.resolution.height, "OpenGL Window", nullptr, nullptr);
    if (window == nullptr)
    {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }

    //Make the window's context current#
    glfwMakeContextCurrent(window);

	//Initialize GLAD
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		cout << "Failed to initialize GLAD. Terminating...." << endl;
		glfwDestroyWindow(window);
		glfwTerminate();
		return -1;
	}

    //Set the viewport size#
    glViewport(0, 0, 800, 600);
    //Register the framebuffer size callback#
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Initialize ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();

    // Setup Platform/Renderer bindings
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 460");

    //Main loop#
    while (!glfwWindowShouldClose(window))
    {
        //Process input#
        ProcessInput(window);
        
        //Start the ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Settings");
        //Add a color picker to the window
        ImGui::ColorEdit3("Window Color", (float*)&settings.backgroundColor);
        //Add a resolution selector to the window
        ImGui::SliderInt("Width", &settings.resolution.width, 800, 1920);
        ImGui::SliderInt("Height", &settings.resolution.height, 600, 1080);

        if (ImGui::Button("Apply Resolution")) {
            glfwSetWindowSize(window, settings.resolution.width, settings.resolution.height);
            glViewport(0, 0, settings.resolution.width, settings.resolution.height);
        }

        ImGui::End();

        //Rendering
        ImGui::Render();

        //Render here#
        glClearColor(settings.backgroundColor.r, settings.backgroundColor.g, settings.backgroundColor.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Render ImGui on top
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        //Swap front and back buffers#
        glfwSwapBuffers(window);

        //Poll for and process events#
        glfwPollEvents();
 
    }
    
    //Cleanup ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    //Terminate GLFW#
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;

}

//Callback function to adjust the viewport when the window is resized#
void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

//Function to process input#
void ProcessInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

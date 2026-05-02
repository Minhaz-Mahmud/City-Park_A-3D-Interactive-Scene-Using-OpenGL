#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "shader_m.h"
#include <iostream>
#include <vector>
#include "stb_image.h"
#include "drawFunctions.h"

using namespace std;


// Settings
const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 800;

// Camera 
glm::vec3 cameraPos = glm::vec3(0.0f, 20.0f, 55.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, -0.3f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
bool firstMouse = true;
float yaw = -90.0f, pitch = -15.0f, lastX = 600.0f, lastY = 400.0f;
float deltaTime = 0.0f, lastFrame = 0.0f;

//park gate
float g_gateAngle = 180.0f;
bool  g_gateOpen = false;
bool  g_gateKeyHeld = false;

// Light States
bool dirOn = true, ptOn = true,  spotOn = true;
bool ambToggle = true, diffToggle = true, specToggle = true;

//toggle
 


// PROTOTYPES 
void processInput(GLFWwindow* window);
//void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
unsigned int loadTexture(char const* path, GLenum textureWrappingModeS, GLenum textureWrappingModeT, GLenum textureFilteringModeMin, GLenum textureFilteringModeMax);



int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "City Park", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    //glfwSetCursorPosCallback(window, mouse_callback);
    //glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;
    glEnable(GL_DEPTH_TEST);


    auto loadTex = [](const char* path) -> unsigned int {
        unsigned int tex;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        stbi_set_flip_vertically_on_load(true);
        int w, h, ch;
        unsigned char* data = stbi_load(path, &w, &h, &ch, 0);
        if (data) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
        }
        stbi_image_free(data);
        return tex;
        };

    ballTex = loadTex("ball.jpg");
    unsigned int hutWallTex = loadTex("wood.jpg");  
    unsigned int hutRoofTex = loadTex("bark.jpg");  
    unsigned int grassTex = loadTex("grass.jpg");
    unsigned int roadTex = loadTex("road.jpg");
    unsigned int g_slideTex = loadTex("slide.jpg");
    g_barkTex = loadTex("bark.jpg");   
    g_leafTex = loadTex("leaf.jpg");   
    g_fenceTex = loadTex("wood.jpg");
    g_metalTex = loadTex("metal.jpg");    
    g_gondolaTex = loadTex("gondola.jpg");  
    g_waterTex = loadTex("water.png");   
  //  g_stoneTex = loadTex("stone.jpg");
    string laughEmoPath = "stone.jpg";
    brick = loadTex("brick.jpg");

    g_stoneTex = loadTexture(laughEmoPath.c_str(), GL_REPEAT, GL_REPEAT, GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR);
 

 
    Shader ourShader("vertexShader.vs", "fragmentShader.fs");

    float vertices[] = {
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,

        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 1.0f,

        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,

         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,

        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
    };
    unsigned int indices[] = {
        0,1,2,2,3,0,   4,5,6,6,7,4,   8,9,10,10,11,8,
        12,13,14,14,15,12, 16,17,18,18,19,16, 20,21,22,22,23,20
    };

    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO); glGenBuffers(1, &VBO); glGenBuffers(1, &EBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
 
    buildTreeMeshes(); 
    initWasteBin();

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);
        glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ourShader.use();

        ourShader.setFloat("time", (float)glfwGetTime());
        ourShader.setInt("blendMode", 0);
        ourShader.setVec4("vertColor1", glm::vec4(1.0f));
        ourShader.setVec4("vertColor2", glm::vec4(1.0f));

        // Lighting 
        ourShader.setInt("diffuseTexture", 0);
        ourShader.setVec3("viewPos", cameraPos);
        ourShader.setFloat("dirLightOn", dirOn ? 1.0f : 0.0f);
        ourShader.setFloat("pointLightOn", ptOn ? 1.0f : 0.0f);
        ourShader.setFloat("spotLightOn", spotOn ? 1.0f : 0.0f);  
        ourShader.setFloat("ambOn", ambToggle ? 1.0f : 0.0f);
        ourShader.setFloat("diffOn", diffToggle ? 1.0f : 0.0f);
        ourShader.setFloat("specOn", specToggle ? 1.0f : 0.0f);

        // Camera matrices
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)width / (float)height, 0.1f, 200.0f);
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);



        // =============================================
        //   PARK STARTS
        // =============================================


        // waste bins
        drawWasteBin(ourShader, glm::vec3(22.0f, 0.0f, -58.0f));
        drawWasteBin(ourShader, glm::vec3(26.0f, 0.0f, 54.0f));
        drawWasteBin(ourShader, glm::vec3(-32.0f, 0.0f, -58.0f));
        drawWasteBin(ourShader, glm::vec3(-36.0f, 0.0f, 54.0f));

        
        //Restarant
        drawCafe(ourShader, VAO, { 62.0f, 0.0f, -45.0f }, currentFrame);


        //Swing
        drawSwing(ourShader, VAO, { -22.0f, 0.0f, 45.0f }, currentFrame);

         //TRee
        drawParkTree(ourShader, glm::vec3(-40.0f, 0.0f, 40.0f));
        drawParkTree(ourShader, glm::vec3(-20.0f, 0.0f, -55.0f));
        drawParkTree(ourShader, glm::vec3(40.0f, 0.0f, 25.0f));
        

        // Grass
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, grassTex);
        ourShader.setVec2("texScale", glm::vec2(5.0f, 5.0f));
        drawCube(ourShader, VAO,
            glm::translate(glm::mat4(1.0f), { 0.0f, -0.05f, -5.0f }),
            { 170.0f, 0.1f, 165.0f },
            { 1.0f, 1.0f, 1.0f, 1.0f }, true);
        glBindTexture(GL_TEXTURE_2D, 0);





        // Road 
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, roadTex);
        ourShader.setVec2("texScale", glm::vec2(2.0f, 32.0f)); 
        drawPath(ourShader, VAO, { 0.0f, 00.0f, 40.0f }, { 10.0f, 0.05f, 55.0f });
        drawPath(ourShader, VAO, { 0.0f, 00.0f, -43.0f }, { 10.0f, 0.05f, 64.0f });
        drawPath(ourShader, VAO, { -40.0f, 00.0f, 00.0f }, { 55.0f, 0.05f, 10.0f });
        drawPath(ourShader, VAO, {  40.0f, 00.0f, 00.0f }, { 55.0f, 0.05f, 10.0f });
        glBindTexture(GL_TEXTURE_2D, 0);


        //slides
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, g_slideTex);
        ourShader.setVec2("texScale", glm::vec2(1.0f, 1.0f));
        drawSlide(ourShader, VAO, { -48.0f, 0.0f, 14.0f }, 0.0f, g_slideTex);
        drawSlide(ourShader, VAO, { -48.0f, 0.0f, 23.0f }, 0.0f, g_slideTex);
        glBindTexture(GL_TEXTURE_2D, 0);

        //  POND 
        drawPond(ourShader, VAO, { 0.0f, 0.02f, 0.0f });

        //  Hut
        drawHut(ourShader, VAO,
            { 42.0f, 0.0f, 43.0f },
            hutWallTex,
            hutRoofTex);

        //FOUNTAIN
       
        drawFountain(ourShader, VAO, { 0.0f, 0.0f, 38.0f }, currentFrame);
        drawFountain(ourShader, VAO, { 0.0f, 0.0f, -38.0f }, currentFrame);
        drawFountain(ourShader, VAO, { 38.0f, 0.0f, 0.0f }, currentFrame);
        drawFountain(ourShader, VAO, { -38.0f, 0.0f, 0.0f }, currentFrame);

        //BENCHES 
    
        drawBench(ourShader, VAO, { 41.0f, 0.0f, 15.0f }, -90.0f);
        drawBench(ourShader, VAO, { 12.0f, 0.0f, -39.0f }, 0.0f);
        drawBench(ourShader, VAO, { -28.0f, 0.0f,- 39.0f }, 0.0f);

        
        
        
       

    

        //LAMPS 
        float lampXL = -10.0f, lampXR = 8.0f;
        for (float lz : {50.0f, 40.0f}) {
            drawLamp(ourShader, VAO, { lampXL, 0.0f, lz });
            drawLamp(ourShader, VAO, { lampXR, 0.0f, lz });
        }

        //FERRIS WHEEL 
        drawFerrisWheel(ourShader, VAO, currentFrame, { -45.0f, 0.0f, -28.0f });

        // PARK ENTRANCE GATE 
        drawParkGate(ourShader, VAO, { 0.0f, 0.0f, 60.0f },g_gateAngle);



        //PICKET FENCE 
        
        ourShader.setVec2("texScale", glm::vec2(1.0f, 2.0f));
        drawParkFence(ourShader, VAO);
        

      
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}




// -------------------------------------------------------
//  INPUT
// -------------------------------------------------------
void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float speed = 18.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) cameraPos += speed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) cameraPos -= speed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
    // Fly up/down
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) cameraPos.y += speed;
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) cameraPos.y -= speed;

    if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS) blend = 1;
    if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS) blend = 2;
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) blend = 0;

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) cameraPos -= speed * cameraFront;

    static bool keys[1024] = { false };
    auto toggle = [&](int k, bool& v) {
        if (glfwGetKey(window, k) == GLFW_PRESS && !keys[k]) { v = !v; keys[k] = true; }
        if (glfwGetKey(window, k) == GLFW_RELEASE)               keys[k] = false;
        };
    toggle(GLFW_KEY_1, dirOn);
    toggle(GLFW_KEY_2, ptOn);
    toggle(GLFW_KEY_3, spotOn);   
    toggle(GLFW_KEY_5, ambToggle);
    toggle(GLFW_KEY_6, diffToggle);
    toggle(GLFW_KEY_7, specToggle);


    //park gate
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) {
        if (!g_gateKeyHeld) {
            g_gateOpen = !g_gateOpen;
            g_gateAngle = g_gateOpen ? 180.0f : -90.0f; 
            g_gateKeyHeld = true;
        }
    }
    else {
        g_gateKeyHeld = false;
    }

    //Directioon Control

    float rotSpeed = 60.0f * deltaTime; 

    // LEFT/RIGHT 
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        yaw -= rotSpeed;

    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        yaw += rotSpeed;

    // UP/DOWN 
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        pitch += rotSpeed;

    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        pitch -= rotSpeed;

    // Clamp pitch 
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    // Recalculate direction 
    cameraFront = glm::normalize(glm::vec3(
        cos(glm::radians(yaw)) * cos(glm::radians(pitch)),
        sin(glm::radians(pitch)),
        sin(glm::radians(yaw)) * cos(glm::radians(pitch))
    ));
}

//void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) {
//    float xpos = (float)xposIn, ypos = (float)yposIn;
//    if (firstMouse) { lastX = xpos; lastY = ypos; firstMouse = false; }
//    float xoff = (xpos - lastX) * 0.08f;
//    float yoff = (lastY - ypos) * 0.08f;
//    lastX = xpos; lastY = ypos;
//    yaw += xoff;
//    pitch += yoff;
//    if (pitch > 89.0f) pitch = 89.0f;
//    if (pitch < -89.0f) pitch = -89.0f;
//    cameraFront = glm::normalize(glm::vec3(
//        cos(glm::radians(yaw)) * cos(glm::radians(pitch)),
//        sin(glm::radians(pitch)),
//        sin(glm::radians(yaw)) * cos(glm::radians(pitch))
//    ));
//}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}



unsigned int loadTexture(char const* path, GLenum textureWrappingModeS, GLenum textureWrappingModeT, GLenum textureFilteringModeMin, GLenum textureFilteringModeMax)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path, &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, textureWrappingModeS);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, textureWrappingModeT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, textureFilteringModeMin);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, textureFilteringModeMax);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}
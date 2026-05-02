#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include "shader_m.h"

#include <vector>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


using namespace std;



// global mesh vectors 
extern vector<float> coordinates;
extern vector<float> normals;
extern vector<float> vertices;
extern vector<int>   indices;

// tree VAOs
extern unsigned int trunkVAO;
extern unsigned int branchVAO;
extern vector<int>  trunkIndices;
extern vector<int>  branchIndices;

// function declarations
unsigned int hollowBezier(GLfloat ctrlpoints[], int L);
void buildTreeMeshes();
void drawMesh(Shader& shader, unsigned int VAO,
    vector<int>& idx, glm::mat4 model,
    glm::vec3 color);
void drawBranches(Shader& shader, glm::mat4 parentModel,
    int depth, glm::vec3 brown, glm::vec3 green);
void drawParkTree(Shader& shader, glm::vec3 position);
void drawTreeMesh(Shader& shader, unsigned int VAO,
    vector<int>& idx, glm::mat4 model,
    glm::vec3 color);

// Global textures 
extern unsigned int g_barkTex;
extern unsigned int g_leafTex;
extern unsigned int g_fenceTex;
extern unsigned int g_metalTex;
extern unsigned int g_gondolaTex;
extern unsigned int g_waterTex;
extern unsigned int g_stoneTex;
extern unsigned int ballTex;
extern  int blend;
extern unsigned int brick;


// Prototypes
void drawSwing(Shader& s, unsigned int vao, glm::vec3 p, float time);
void drawCube(Shader& s, unsigned int vao, glm::mat4 m, glm::vec3 sc, glm::vec4 c, bool textured = false);
void drawCafe(Shader& s, unsigned int vao, glm::vec3 p, float time);
void drawBench(Shader& s, unsigned int vao, glm::vec3 p, float rot);
void drawLamp(Shader& s, unsigned int vao, glm::vec3 p);
void drawPond(Shader& s, unsigned int vao, glm::vec3 p);
void drawFountain(Shader& s, unsigned int vao, glm::vec3 p, float time);
void drawPath(Shader& s, unsigned int vao, glm::vec3 position, glm::vec3 size);
void drawParkGate(Shader& s, unsigned int vao, glm::vec3 p, float gateAngle);
void drawSlide(Shader& s, unsigned int vao, glm::vec3 p, float rot, unsigned int slideTex);
void drawFerrisWheel(Shader& s, unsigned int vao, float time, glm::vec3 p);
void drawFenceSegment(Shader& s, unsigned int vao, glm::vec3 start, glm::vec3 end, float height = 3.5f, float picketSpacing = 0.55f);
void drawParkFence(Shader& s, unsigned int vao);
void drawProperSphere(Shader& s, glm::vec3 center, float radius,glm::vec4 color, bool textured = false,int stacks = 18, int sectors = 36);
void drawProperCone(Shader& s, glm::vec3 center, float radius, float height,
    glm::vec4 color, bool textured, int sectors = 36);

void drawHut(Shader& s, unsigned int vao, glm::vec3 p,
    unsigned int wallTex, unsigned int roofTex);
static void drawCafeSet(Shader& s, unsigned int vao,
    glm::vec3 center, glm::vec4 tableCol,
    glm::vec4 seatCol, glm::vec4 metalCol,
    unsigned int woodTex);


extern unsigned int wasteBinVAO;
extern vector<int>  wasteBinIndices;
extern vector<float> wasteBinVertices;

void initWasteBin();
void drawWasteBin(Shader& shader, glm::vec3 position);
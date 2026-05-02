#include "drawFunctions.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glad/glad.h>
#include "shader_m.h"

using namespace std;



// Waste bin 
GLfloat wasteBinPoints[] = {
    0.17f, -1.0f, 0.0f,   
    0.19f, -0.9f, 0.0f,   
    0.21f, -0.5f, 0.0f,   
    0.23f,  0.0f, 0.0f,   
    0.25f,  0.5f, 0.0f,   
    0.27f,  0.8f, 0.0f,   
    0.28f,  1.0f, 0.0f,   
};
int wasteBinPointCount = 7;

// VAO and indices for waste bin
unsigned int wasteBinVAO;
vector<int>  wasteBinIndices;
vector<float> wasteBinVertices;

void initWasteBin()
{
    coordinates.clear();
    normals.clear();
    vertices.clear();
    indices.clear();

    wasteBinVAO = hollowBezier(wasteBinPoints, wasteBinPointCount - 1);
    wasteBinVertices = vertices;
    wasteBinIndices = indices;
}


void drawWasteBin(Shader& shader, glm::vec3 position)
{
    shader.setBool("useTexture", false);
    shader.setInt("blendMode", 0);

    glm::vec3 red(0.8f, 0.1f, 0.1f);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::scale(model, glm::vec3(5.50f, 2.5f, 5.50f));

    shader.setMat4("model", model);
    shader.setVec4("objectColor", glm::vec4(red, 1.0f));

    glBindVertexArray(wasteBinVAO);
    glDrawElements(GL_TRIANGLES,
        (unsigned int)wasteBinIndices.size(),
        GL_UNSIGNED_INT,
        (void*)0);
    glBindVertexArray(0);
}



// Global texture IDs 
unsigned int g_barkTex = 0;
unsigned int g_leafTex = 0;
unsigned int g_fenceTex = 0;
unsigned int g_metalTex = 0;
unsigned int g_gondolaTex = 0;
unsigned int g_waterTex = 0;
unsigned int g_stoneTex = 0;
unsigned int ballTex = 0;
int blend = 0;
unsigned int brick = 0;

//global vectors

vector<float> coordinates;
vector<float> normals;
vector<float> vertices;
vector<int>   indices;



// Trunk shape
GLfloat trunkPoints[] = {
    0.00f, -1.00f, 0.0f,   
    0.45f, -1.00f, 0.0f,   
    0.30f, -0.60f, 0.0f,   
    0.20f, -0.10f, 0.0f,  
    0.16f,  0.40f, 0.0f,   
    0.10f,  0.80f, 0.0f,   
    0.05f,  1.00f, 0.0f,   
};
int trunkPointCount = 7;

// Branch cylinder
GLfloat branchPoints[] = {
    0.12f,  0.0f, 0.0f,    
    0.08f,  0.4f, 0.0f,    
    0.04f,  0.8f, 0.0f,    
    0.00f,  1.0f, 0.0f,    
};
int branchPointCount = 4;


// Global mesh storage
vector<float> trunkCoordinates, trunkNormals;
vector<float> trunkVertices;
vector<int>   trunkIndices;
unsigned int  trunkVAO;

vector<float> branchCoordinates, branchNormals;
vector<float> branchVertices;
vector<int>   branchIndices;
unsigned int  branchVAO;


//meshes 

void buildTreeMeshes()
{
    //build trunk mesh 
    coordinates.clear();
    normals.clear();
    vertices.clear();
    indices.clear();
   
    trunkVAO = hollowBezier(trunkPoints, trunkPointCount - 1);
    trunkCoordinates = coordinates;
    trunkNormals = normals;
    trunkVertices = vertices;
    trunkIndices = indices;

    // build branch mesh
    coordinates.clear();
    normals.clear();
    vertices.clear();
    indices.clear();
    branchVAO = hollowBezier(branchPoints, branchPointCount - 1);
    branchCoordinates = coordinates;
    branchNormals = normals;
    branchVertices = vertices;
    branchIndices = indices;
}


// Render Helpers

void drawTreeMesh(Shader& shader, unsigned int VAO,
    vector<int>& idx, glm::mat4 model,
    glm::vec3 color)
{
    shader.setMat4("model", model);
    shader.setVec4("objectColor", glm::vec4(color, 1.0f));
    shader.setBool("useTexture", false);  

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES,
        (unsigned int)idx.size(),
        GL_UNSIGNED_INT,
        (void*)0);
    glBindVertexArray(0);
}

void drawMesh(Shader& shader, unsigned int VAO,
    vector<int>& idx, glm::mat4 model,
    glm::vec3 color)
{
    shader.setMat4("model", model);
    shader.setVec3("material.ambient", color * 0.3f);
    shader.setVec3("material.diffuse", color);
    shader.setVec3("material.specular", glm::vec3(0.1f, 0.1f, 0.1f));
    shader.setFloat("material.shininess", 16.0f);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES,
        (unsigned int)idx.size(),
        GL_UNSIGNED_INT,
        (void*)0);
    glBindVertexArray(0);
}

// Fractal branch recursion 
const int   MAX_DEPTH = 3;
const int   CHILDREN_NUMBER = 4;
const float BRANCH_SHRINK = 0.75f;

void drawBranches(Shader& shader, glm::mat4 parentModel,
    int depth, glm::vec3 brown, glm::vec3 green)
{
    if (depth >= MAX_DEPTH) return;

    float branchScale = pow(BRANCH_SHRINK, depth);
    float branchHeight = 5.0f * branchScale; 

    for (int i = 0; i < CHILDREN_NUMBER; i++)
    {
        float angle = (2.0f * 3.14159f / CHILDREN_NUMBER) * i;
        angle += (float)i * 0.2f * depth; 

        glm::mat4 model = parentModel;
        model = glm::rotate(model, angle, glm::vec3(0.0f, 1.0f, 0.0f));

        
        float tiltAngle = 45.0f + (depth * 10.0f);
        model = glm::rotate(model, glm::radians(tiltAngle), glm::vec3(1.0f, 0.0f, 0.0f));

        glm::mat4 drawModel = glm::scale(model, glm::vec3(branchScale * 0.9f, branchHeight, branchScale * 0.9f));
        drawTreeMesh(shader, branchVAO, branchIndices, drawModel, brown);

        glm::mat4 childBase = model;
        childBase = glm::translate(childBase, glm::vec3(0.0f, branchHeight * 0.95f, 0.0f));

        if (depth == MAX_DEPTH - 1)
        {
            
            glm::mat4 leafModel = glm::mat4(1.0f);
            glm::vec3 tipPos = glm::vec3(childBase[3]);
            leafModel = glm::translate(leafModel, tipPos);

            
            leafModel = glm::scale(leafModel, glm::vec3(2.0f, 1.5f, 2.0f));
            drawTreeMesh(shader, trunkVAO, trunkIndices, leafModel, green);
        }
        else
        {
            drawBranches(shader, childBase, depth + 1, brown, green);

            // Mid branch leaves 
            glm::mat4 clusterBase = model;
            clusterBase = glm::translate(clusterBase, glm::vec3(0.0f, branchHeight * 0.5f, 0.0f));

            glm::mat4 midLeafModel = glm::scale(glm::mat4(1.0f), glm::vec3(1.8f, 1.5f, 1.8f)); 
            midLeafModel = glm::translate(glm::mat4(1.0f), glm::vec3(clusterBase[3])) * midLeafModel;
            midLeafModel = glm::rotate(midLeafModel, glm::radians(45.0f * (float)i), glm::vec3(0, 1, 0));
            drawTreeMesh(shader, trunkVAO, trunkIndices, midLeafModel, green);
        }
    }
}

//COmplete TRee
void drawParkTree(Shader& shader, glm::vec3 position)
{
    glm::vec3 brown(0.38f, 0.22f, 0.12f);
    glm::vec3 green(0.18f, 0.42f, 0.15f);

    // TRUNK 
    float trunkScaleXZ = 1.3f; 
    float trunkScaleY = 7.0f; 

    glm::mat4 trunkModel = glm::mat4(1.0f);
    trunkModel = glm::translate(trunkModel, position + glm::vec3(0.0f, trunkScaleY, 0.0f));
    trunkModel = glm::scale(trunkModel, glm::vec3(trunkScaleXZ, trunkScaleY, trunkScaleXZ));
    drawTreeMesh(shader, trunkVAO, trunkIndices, trunkModel, brown);

    // TIER 
    int tiers = 2;
    for (int tier = 0; tier < tiers; tier++)
    {
        
        float heightPercent = (tier == 0) ? 0.6f : 1.1f;

        float branchY = position.y + (trunkScaleY * 2.0f * heightPercent);

        glm::mat4 branchBase = glm::mat4(1.0f);
        branchBase = glm::translate(branchBase, glm::vec3(position.x, branchY, position.z));

        if (tier == 1) branchBase = glm::rotate(branchBase, glm::radians(45.0f), glm::vec3(0.0f, 1.0f, 0.0f));

        drawBranches(shader, branchBase, 0, brown, green);
    }
}




//Swing

void drawSwing(Shader& s, unsigned int vao, glm::vec3 p, float time)
{
    glm::vec4 metal = { 0.45f, 0.45f, 0.50f, 1.0f };  
    glm::vec4 wood = { 0.55f, 0.32f, 0.10f, 1.0f };  
    glm::vec4 rope = { 0.75f, 0.65f, 0.45f, 1.0f };  

    float frameH = 8.0f;   
    float frameW = 10.0f;  
    float legTilt = 1.5f;   
    float ropeLen = 5.5f;   
    float seatW = 1.8f;   
    float poleR = 0.25f;  

    //  SWING ANGLE
    float swingAngle1 = sin(time * 1.2f) * glm::radians(30.0f);  
    float swingAngle2 = sin(time * 1.2f + 1.0f) * glm::radians(25.0f);  

   
    // Front-left leg
    {
        glm::vec3 top = p + glm::vec3(-frameW * 0.5f, frameH, 0.0f);
        glm::vec3 botF = p + glm::vec3(-frameW * 0.5f, 0.0f, legTilt);
        glm::vec3 botB = p + glm::vec3(-frameW * 0.5f, 0.0f, -legTilt);
        glm::vec3 mid = (top + botF) * 0.5f;
        float     len = glm::length(top - botF);
        float     ang = atan2(top.z - botF.z, top.y - botF.y);
        glm::mat4 m = glm::translate(glm::mat4(1.0f), mid);
        m = glm::rotate(m, -ang, glm::vec3(1, 0, 0));
        drawCube(s, vao, m, { poleR, len, poleR }, metal);

        glm::vec3 mid2 = (top + botB) * 0.5f;
        float     ang2 = atan2(top.z - botB.z, top.y - botB.y);
        glm::mat4 m2 = glm::translate(glm::mat4(1.0f), mid2);
        m2 = glm::rotate(m2, -ang2, glm::vec3(1, 0, 0));
        drawCube(s, vao, m2, { poleR, len, poleR }, metal);
    }

    //  A FRAME RIGHT 
    {
        glm::vec3 top = p + glm::vec3(frameW * 0.5f, frameH, 0.0f);
        glm::vec3 botF = p + glm::vec3(frameW * 0.5f, 0.0f, legTilt);
        glm::vec3 botB = p + glm::vec3(frameW * 0.5f, 0.0f, -legTilt);
        glm::vec3 mid = (top + botF) * 0.5f;
        float     len = glm::length(top - botF);
        float     ang = atan2(top.z - botF.z, top.y - botF.y);
        glm::mat4 m = glm::translate(glm::mat4(1.0f), mid);
        m = glm::rotate(m, -ang, glm::vec3(1, 0, 0));
        drawCube(s, vao, m, { poleR, len, poleR }, metal);

        glm::vec3 mid2 = (top + botB) * 0.5f;
        float     ang2 = atan2(top.z - botB.z, top.y - botB.y);
        glm::mat4 m2 = glm::translate(glm::mat4(1.0f), mid2);
        m2 = glm::rotate(m2, -ang2, glm::vec3(1, 0, 0));
        drawCube(s, vao, m2, { poleR, len, poleR }, metal);
    }

    //TOP BAR
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(0.0f, frameH, 0.0f)),
        { frameW + poleR, poleR, poleR }, metal);

    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(0.0f-5, frameH, 0.0f)),
        { poleR, poleR, 3.2f }, metal);

    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(0.0f + 5, frameH, 0.0f)),
        { poleR, poleR, 3.2f }, metal);

    //  SWING 1
    {
        glm::vec3 hangPoint = p + glm::vec3(-frameW * 0.25f, frameH, 0.0f);

      
        glm::vec3 ropeTopL = hangPoint + glm::vec3(-seatW * 0.4f, 0.0f, 0.0f);
        glm::vec3 ropeTopR = hangPoint + glm::vec3(seatW * 0.4f, 0.0f, 0.0f);

        // Seat position 
        float seatY = frameH - ropeLen * cos(swingAngle1);
        float seatZ = ropeLen * sin(swingAngle1);
        glm::vec3 seatCenter = hangPoint + glm::vec3(0.0f, -ropeLen * cos(swingAngle1), ropeLen * sin(swingAngle1));

        //  rope left
        glm::vec3 ropeBotL = seatCenter + glm::vec3(-seatW * 0.4f, 0.0f, 0.0f);
        glm::vec3 ropeMidL = (ropeTopL + ropeBotL) * 0.5f;
        float     ropeActualLen = glm::length(ropeBotL - ropeTopL);
        float     ropeAng = atan2(ropeBotL.z - ropeTopL.z, ropeTopL.y - ropeBotL.y);
        glm::mat4 rL = glm::translate(glm::mat4(1.0f), ropeMidL);
        rL = glm::rotate(rL, -ropeAng, glm::vec3(1, 0, 0));
        drawCube(s, vao, rL, { 0.08f, ropeActualLen, 0.08f }, rope);

        //  rope right
        glm::vec3 ropeBotR = seatCenter + glm::vec3(seatW * 0.4f, 0.0f, 0.0f);
        glm::vec3 ropeMidR = (ropeTopR + ropeBotR) * 0.5f;
        glm::mat4 rR = glm::translate(glm::mat4(1.0f), ropeMidR);
        rR = glm::rotate(rR, -ropeAng, glm::vec3(1, 0, 0));
        drawCube(s, vao, rR, { 0.08f, ropeActualLen, 0.08f }, rope);

        // Draw seat 
        glm::mat4 seatM = glm::translate(glm::mat4(1.0f), seatCenter);
        seatM = glm::rotate(seatM, swingAngle1, glm::vec3(1, 0, 0));
        drawCube(s, vao, seatM, { seatW, 0.15f, 0.8f }, wood);
    }

    //  SWING 2  
    {
        glm::vec3 hangPoint = p + glm::vec3(frameW * 0.25f, frameH, 0.0f);

        glm::vec3 seatCenter = hangPoint + glm::vec3(0.0f, -ropeLen * cos(swingAngle2), ropeLen * sin(swingAngle2));
        float     ropeAng = atan2(seatCenter.z - hangPoint.z, hangPoint.y - seatCenter.y);

        // Rope left
        glm::vec3 ropeTopL = hangPoint + glm::vec3(-seatW * 0.4f, 0.0f, 0.0f);
        glm::vec3 ropeBotL = seatCenter + glm::vec3(-seatW * 0.4f, 0.0f, 0.0f);
        glm::vec3 ropeMidL = (ropeTopL + ropeBotL) * 0.5f;
        float     ropeActualLen = glm::length(ropeBotL - ropeTopL);
        glm::mat4 rL = glm::translate(glm::mat4(1.0f), ropeMidL);
        rL = glm::rotate(rL, -ropeAng, glm::vec3(1, 0, 0));
        drawCube(s, vao, rL, { 0.08f, ropeActualLen, 0.08f }, rope);

        // Rope right
        glm::vec3 ropeTopR = hangPoint + glm::vec3(seatW * 0.4f, 0.0f, 0.0f);
        glm::vec3 ropeBotR = seatCenter + glm::vec3(seatW * 0.4f, 0.0f, 0.0f);
        glm::vec3 ropeMidR = (ropeTopR + ropeBotR) * 0.5f;
        glm::mat4 rR = glm::translate(glm::mat4(1.0f), ropeMidR);
        rR = glm::rotate(rR, -ropeAng, glm::vec3(1, 0, 0));
        drawCube(s, vao, rR, { 0.08f, ropeActualLen, 0.08f }, rope);

        // Seat
        glm::mat4 seatM = glm::translate(glm::mat4(1.0f), seatCenter);
        seatM = glm::rotate(seatM, swingAngle2, glm::vec3(1, 0, 0));
        drawCube(s, vao, seatM, { seatW, 0.15f, 0.8f }, wood);
    }
}





//  Bezier tool 
long long nCr(int n, int r)
{
    if (r > n / 2) r = n - r;
    long long ans = 1;
    for (int i = 1; i <= r; i++)
    {
        ans *= n - r + i;
        ans /= i;
    }
    return ans;
}

void BezierCurve(double t, float xy[2], GLfloat ctrlpoints[], int L)
{
    double y = 0, x = 0;
    t = t > 1.0 ? 1.0 : t;
    for (int i = 0; i < L + 1; i++)
    {
        long long ncr = nCr(L, i);
        double oneMinusTpow = pow(1 - t, double(L - i));
        double tPow = pow(t, double(i));
        double coef = oneMinusTpow * tPow * ncr;
        x += coef * ctrlpoints[i * 3];
        y += coef * ctrlpoints[(i * 3) + 1];
    }
    xy[0] = float(x);
    xy[1] = float(y);
}

unsigned int hollowBezier(GLfloat ctrlpoints[], int L)
{
    const double pi = 3.14159265389;
    const int nt = 10;
    const int ntheta = 20;

    int i, j;
    float x, y, z, r;
    float theta;
    float nx, ny, nz, lengthInv;
    const float dtheta = 2 * pi / ntheta;
    float t = 0;
    float dt = 1.0 / nt;
    float xy[2];

    
    coordinates.clear();
    normals.clear();
    vertices.clear();
    indices.clear();

    for (i = 0; i <= nt; ++i)
    {
        BezierCurve(t, xy, ctrlpoints, L);
        r = xy[0];
        y = xy[1];
        theta = 0;
        t += dt;
        lengthInv = 1.0 / r;

        for (j = 0; j <= ntheta; ++j)
        {
            double cosa = cos(theta);
            double sina = sin(theta);
            z = -r * sina;
            x = r * cosa;

            coordinates.push_back(x);
            coordinates.push_back(y);
            coordinates.push_back(z);

            nx = x * lengthInv;
            ny = 0;
            nz = z * lengthInv;

            normals.push_back(nx);
            normals.push_back(ny);
            normals.push_back(nz);

            theta += dtheta;
        }
    }

    int k1, k2;
    for (int i = 0; i < nt; ++i)
    {
        k1 = i * (ntheta + 1);
        k2 = k1 + ntheta + 1;
        for (int j = 0; j < ntheta; ++j, ++k1, ++k2)
        {
            indices.push_back(k1);
            indices.push_back(k2);
            indices.push_back(k1 + 1);

            indices.push_back(k1 + 1);
            indices.push_back(k2);
            indices.push_back(k2 + 1);
        }
    }

    size_t count = coordinates.size();
    for (int i = 0; i < count; i += 3)
    {
        vertices.push_back(coordinates[i]);
        vertices.push_back(coordinates[i + 1]);
        vertices.push_back(coordinates[i + 2]);
        vertices.push_back(normals[i]);
        vertices.push_back(normals[i + 1]);
        vertices.push_back(normals[i + 2]);
    }

    unsigned int bezierVAO;
    glGenVertexArrays(1, &bezierVAO);
    glBindVertexArray(bezierVAO);

    unsigned int bezierVBO;
    glGenBuffers(1, &bezierVBO);
    glBindBuffer(GL_ARRAY_BUFFER, bezierVBO);
    glBufferData(GL_ARRAY_BUFFER,
        (unsigned int)vertices.size() * sizeof(float),
        vertices.data(), GL_STATIC_DRAW);

    unsigned int bezierEBO;
    glGenBuffers(1, &bezierEBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, bezierEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
        (unsigned int)indices.size() * sizeof(unsigned int),
        indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    int stride = 24;
    glVertexAttribPointer(0, 3, GL_FLOAT, false, stride, (void*)0);
    glVertexAttribPointer(1, 3, GL_FLOAT, false, stride,
        (void*)(sizeof(float) * 3));

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    return bezierVAO;
}






// ------------------------------------------------------ -
//  IMPLEMENTATIONS
// -------------------------------------------------------


//FENCE FUNCTION

void drawFenceSegment(Shader & s, unsigned int vao,
    glm::vec3 start, glm::vec3 end,
    float height, float picketSpacing)
{
    
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_fenceTex);
    s.setVec2("texScale", glm::vec2(0.4f, 0.1f));  

    glm::vec4 woodCol = { 1.0f, 1.0f, 1.0f, 1.0f };

    glm::vec3 dir = end - start;
    float     total = glm::length(dir);
    glm::vec3 unit = glm::normalize(dir);

    glm::vec3 worldUp = glm::vec3(0, 1, 0);
    glm::vec3 side = glm::normalize(glm::cross(worldUp, unit)); 

    
    float angle = atan2(unit.x, unit.z);

     
    auto drawPost = [&](glm::vec3 pos) {
        glm::mat4 shaft = glm::translate(glm::mat4(1.0f), pos + glm::vec3(0, height * 0.5f, 0));
        drawCube(s, vao, shaft, { 0.55f, height, 0.55f }, woodCol, true);
        };

    // Draw posts 
    float postSpacing = 5.0f;
    int   numPosts = (int)(total / postSpacing);
    for (int i = 0; i <= numPosts; i++) {
        float t = (numPosts == 0) ? 0.0f : (float)i / (float)numPosts;
        drawPost(start + unit * (t * total));
    }
    drawPost(end);

    float railY[2] = { height * 0.28f, height * 0.72f };
    glm::vec3 mid = (start + end) * 0.5f;

    //dominant axis
    bool runsAlongZ = (fabsf(unit.z) > fabsf(unit.x));

    for (float ry : railY) {
        glm::vec3 railCenter = mid + glm::vec3(0, ry, 0);
        glm::mat4 rm = glm::translate(glm::mat4(1.0f), railCenter);

        glm::vec3 railScale = runsAlongZ
            ? glm::vec3(0.18f, 0.20f, total)   
            : glm::vec3(total, 0.20f, 0.18f);  

        drawCube(s, vao, rm, railScale, woodCol, true);
    }

    //  evenly spaced pickets 
    int   numPickets = std::max(1, (int)(total / picketSpacing));
    float gap = total / (float)(numPickets + 1);

    float pWide = 0.38f;
    float pThin = 0.10f;

    for (int i = 1; i <= numPickets; i++) {
        glm::vec3 pos = start + unit * (gap * (float)i);

        glm::vec3 bodyScale = runsAlongZ
            ? glm::vec3(pThin, height * 0.90f, pWide)   
            : glm::vec3(pWide, height * 0.90f, pThin);  

        glm::mat4 body = glm::translate(glm::mat4(1.0f), pos + glm::vec3(0, height * 0.46f, 0));
        drawCube(s, vao, body, bodyScale, woodCol, true);
    }

    glBindTexture(GL_TEXTURE_2D, 0);
}

void drawParkFence(Shader& s, unsigned int vao)
{
    const float L = -65.0f;   // left  X
    const float R = 65.0f;   // right X
    const float BK = -75.0f;   // back  Z
    const float FR = 60.0f;   // front Z  
    const float H = 3.5f;   // fence height

    // Gate pillar outer edges
    const float gateL = -8.0f;
    const float gateR = 8.0f;

    // BACK wall
    drawFenceSegment(s, vao, { L, 0, BK }, { R,  0, BK }, H);

    // LEFT wall  
    drawFenceSegment(s, vao, { L, 0, BK }, { L,  0, FR }, H);

    // RIGHT wall 
    drawFenceSegment(s, vao, { R, 0, BK }, { R,  0, FR }, H);

    // FRONT LEFT  
    drawFenceSegment(s, vao, { L,     0, FR }, { gateL, 0, FR }, H);

    // FRONT RIGHT 
    drawFenceSegment(s, vao, { gateR, 0, FR }, { R,     0, FR }, H);

    
}




//Function for drawing cube
void drawCube(Shader& s, unsigned int vao, glm::mat4 m, glm::vec3 sc, glm::vec4 c, bool textured) {
    s.setMat4("model", glm::scale(m, sc));
    s.setVec4("objectColor", c);
    s.setBool("useTexture", textured);
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
}




//Sphere function
void drawProperSphere(Shader& s, glm::vec3 center, float radius,
    glm::vec4 color, bool textured, int stacks, int sectors)
{
     
    std::vector<float>        vertices;
    std::vector<unsigned int> indices;

    float sectorStep = 2.0f * glm::pi<float>() / sectors;
    float stackStep = glm::pi<float>() / stacks;

   
    for (int i = 0; i <= stacks; i++) {
        float stackAngle = glm::pi<float>() / 2.0f - i * stackStep; 
        float xy = radius * cosf(stackAngle);
        float z = radius * sinf(stackAngle);

        for (int j = 0; j <= sectors; j++) {
            float sectorAngle = j * sectorStep;

            float x = xy * cosf(sectorAngle);
            float y = xy * sinf(sectorAngle);

            // Normal
            float nx = x / radius;
            float ny = y / radius;
            float nz = z / radius;

            // UV coords
            float u = (float)j / sectors;
            float v = (float)i / stacks;

            // position
            vertices.push_back(x);
            vertices.push_back(z);   
            vertices.push_back(y);
            // normal
            vertices.push_back(nx);
            vertices.push_back(nz);
            vertices.push_back(ny);
            // texcoord
            vertices.push_back(u);
            vertices.push_back(v);
        }
    }

    // Generate indices
    for (int i = 0; i < stacks; i++) {
        int k1 = i * (sectors + 1);
        int k2 = k1 + sectors + 1;
        for (int j = 0; j < sectors; j++, k1++, k2++) {
            if (i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }
            if (i != stacks - 1) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    //  Upload to GPU 
    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
        vertices.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
        indices.data(), GL_DYNAMIC_DRAW);

    // position  — location 0
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // normal    — location 1
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // texcoord  — location 2
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    //  Set uniforms 
    glm::mat4 model = glm::translate(glm::mat4(1.0f), center);
    s.setMat4("model", model);
    s.setVec4("objectColor", color);
    s.setBool("useTexture", textured);

    //  Draw 
    glDrawElements(GL_TRIANGLES, (unsigned int)indices.size(), GL_UNSIGNED_INT, 0);

    // Cleanup 
    glBindVertexArray(0);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}




void drawBench(Shader& s, unsigned int vao, glm::vec3 p, float rot) {
    glm::mat4 m = glm::mat4(1.0f);

    m = glm::translate(m, p);
    m = glm::rotate(m, glm::radians(rot), { 0,1,0 });
    m = glm::scale(m, glm::vec3(2.5f));

    glm::vec4 metal = { 0.25f, 0.25f, 0.25f, 1.0f };
    glm::vec4 wood = { 0.55f, 0.32f, 0.10f, 1.0f };

    // Four legs
    drawCube(s, vao, m * glm::translate(glm::mat4(1.0f), { 0.2f, 0.3f, 0.1f }), { 0.15f, 0.6f, 0.15f }, metal);
    drawCube(s, vao, m * glm::translate(glm::mat4(1.0f), { 2.8f, 0.3f, 0.1f }), { 0.15f, 0.6f, 0.15f }, metal);
    drawCube(s, vao, m * glm::translate(glm::mat4(1.0f), { 0.2f, 0.3f, 0.8f }), { 0.15f, 0.6f, 0.15f }, metal);
    drawCube(s, vao, m * glm::translate(glm::mat4(1.0f), { 2.8f, 0.3f, 0.8f }), { 0.15f, 0.6f, 0.15f }, metal);
    // Seat
    drawCube(s, vao, m * glm::translate(glm::mat4(1.0f), { 1.5f, 0.65f, 0.45f }), { 3.0f, 0.15f, 1.0f }, wood);
    // Backrest
    drawCube(s, vao, m * glm::translate(glm::mat4(1.0f), { 1.5f, 1.1f,  0.05f }), { 3.0f, 0.7f,  0.12f }, wood);
}

void drawLamp(Shader& s, unsigned int vao, glm::vec3 p) {
    // Pole
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, 4.5f, 0)),
        { 0.25f, 9.0f, 0.25f }, { 0.15f, 0.15f, 0.15f, 1.0f });
    // Arm
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0.5f, 9.2f, 0)),
        { 1.2f, 0.2f, 0.2f }, { 0.15f, 0.15f, 0.15f, 1.0f });
    // Lamp head
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(1.0f, 8.8f, -0.3f)),
        { 0.8f, 0.8f, 0.8f }, { 1.0f, 0.98f, 0.75f, 1.0f });
}

void drawPond(Shader& s, unsigned int vao, glm::vec3 p) {
    glm::vec4 white = { 1.0f, 1.0f, 1.0f, 1.0f };
    // STONE BASE 
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(1.5f, 1.5f));
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, -0.3f, 0)),
        { 60.0f, 0.4f, 48.0f }, white, true);  
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, 0.15f, -23.0f)),
        { 60.0f, 0.6f, 2.4f }, white, true);   
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, 0.15f, 23.0f)),
        { 60.0f, 0.6f, 2.4f }, white, true);
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(-29.0f, 0.15f, 0)),
        { 2.4f, 0.6f, 44.0f }, white, true);   
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(29.0f, 0.15f, 0)),
        { 2.4f, 0.6f, 44.0f }, white, true);
    for (int sx : {-1, 1}) for (int sz : {-1, 1})
        drawCube(s, vao, glm::translate(glm::mat4(1.0f),
            p + glm::vec3(sx * 29.0f, 0.25f, sz * 23.0f)),
            { 2.8f, 0.7f, 2.8f }, white, true); 
    glBindTexture(GL_TEXTURE_2D, 0);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));

    // WATER
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_waterTex);
    s.setVec2("texScale", glm::vec2(0.08f, 0.08f));
    s.setVec4("vertColor1", glm::vec4(1.0f, 0.25f, 0.60f, 1.0f));
    s.setVec4("vertColor2", glm::vec4(0.20f, 0.65f, 0.85f, 1.0f));
    s.setInt("blendMode", blend);
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, 0.05f, 0)),
        { 56.0f, 0.08f, 44.0f }, glm::vec4(0.0f, 1.0f, 0.0f, 1.0f), true); 
    glBindTexture(GL_TEXTURE_2D, 0);
    s.setInt("blendMode", 0);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));
    s.setVec4("vertColor1", glm::vec4(1.0f));
    s.setVec4("vertColor2", glm::vec4(1.0f));

    //  BALLS 
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, ballTex);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));
    s.setInt("blendMode", 0);
    drawProperSphere(s, p + glm::vec3(-8.0f, 1.2f, 2.0f), 1.2f, { 1,1,1,1 }, true, 18, 36);  
    drawProperSphere(s, p + glm::vec3(8.0f, 1.2f, -3.0f), 1.0f, { 1,1,1,1 }, true, 18, 36);
    glBindTexture(GL_TEXTURE_2D, 0);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));
    s.setInt("blendMode", 0);

    // LILY PADS 
    glm::vec4 lilyGreen = { 0.13f, 0.50f, 0.18f, 1.0f };
    struct LilyPad { float x, z, size; };
    LilyPad pads[] = {
        {  -8.0f,  5.0f, 1.6f }, {  7.0f, -4.0f, 1.3f },  
        {  -2.0f, -8.0f, 1.1f }, { 10.0f,  7.0f, 1.4f },
        { -12.0f, -3.0f, 1.2f }, {  4.0f, 10.0f, 1.0f },
    };
    for (auto& lp : pads) {
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(lp.x, 0.10f, lp.z)),
            { lp.size, 0.04f, lp.size }, lilyGreen);
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(lp.x, 0.13f, lp.z)),
            { 0.3f, 0.08f, 0.3f }, { 0.95f, 0.85f, 0.20f, 1.0f });
    }

    
    // JETTY + RAISED GAZEBO 
    
    glm::vec4 concrete = { 0.75f, 0.72f, 0.68f, 1.0f };
    glm::vec4 steel = { 0.78f, 0.78f, 0.80f, 1.0f };
    glm::vec4 roofTile = { 0.80f, 0.32f, 0.10f, 1.0f };
    glm::vec4 darkSteel = { 0.20f, 0.20f, 0.22f, 1.0f };
    glm::vec4 pile = { 0.42f, 0.28f, 0.12f, 1.0f };  

    // Jetty
    float jStartZ = 29.5f;  
    float jLen = 10.0f;   
    float jW = 6.0f;      
    float jY = 0.12f;     

    // Gazebo platform 
    float gRaise = 1.8f;
    float gY = jY + gRaise;
    float gZ = jStartZ - jLen - 4.0f;  
    float gW = 14.0f;    
    float gD = 12.0f;    

    //  JETTY DECK 
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(0.5f, 2.0f));
    



  
    
    float jMidZ = jStartZ - jLen * 0.5f;
  
    int   nSteps = 4;
    float stepH = gRaise / nSteps;
    float stepD = 1.0f;
    float stairStartZ = jStartZ - jLen+4;  
    for (int st = 0; st < nSteps; st++) {
        float sY = jY + stepH * (st + 1);
        float sZ = stairStartZ - stepD * st - stepD * 0.5f;
        drawCube(s, vao,
            glm::translate(glm::mat4(1.0f), p + glm::vec3(0, sY - stepH * 0.5f, sZ)),
            { jW, stepH, stepD }, concrete);
    }

    // GAZEBO PLATFORM 
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(1.5f, 1.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(0, gY, gZ)),
        { gW, 0.28f, gD }, concrete, true);
    glBindTexture(GL_TEXTURE_2D, 0);

    //  WOODEN PILES 
    for (float px : {-gW * 0.5f + 0.6f,  gW * 0.5f - 0.6f})
        for (float pz2 : {gZ - gD * 0.5f + 0.6f, gZ + gD * 0.5f - 0.6f}) {
            // tall pile
            drawCube(s, vao,
                glm::translate(glm::mat4(1.0f), p + glm::vec3(px, gY * 0.5f + 1.5f, pz2)),
                { 0.28f, gY + 7.5f, 0.28f }, pile);
            // pile cap 
            drawCube(s, vao,
                glm::translate(glm::mat4(1.0f), p + glm::vec3(px, gY + 0.3f, pz2)),
                { 0.32f, 0.20f, 0.32f }, { 0.30f, 0.18f, 0.08f, 1.0f });
        }

    // GAZEBO COLUMN
    float colH = 5.8f;  
   

    // GAZEBO ROOF 
    float roofY = gY + colH;
    glm::mat4 slopeL = glm::translate(glm::mat4(1.0f), p + glm::vec3(-gW * 0.25f, roofY + 1.1f, gZ));
    slopeL = glm::rotate(slopeL, glm::radians(30.0f), glm::vec3(0, 0, 1));
    drawCube(s, vao, slopeL, { gW * 0.58f, 0.24f, gD + 0.8f }, roofTile);
    glm::mat4 slopeR = glm::translate(glm::mat4(1.0f), p + glm::vec3(gW * 0.25f, roofY + 1.1f, gZ));
    slopeR = glm::rotate(slopeR, glm::radians(-30.0f), glm::vec3(0, 0, 1));
    drawCube(s, vao, slopeR, { gW * 0.58f, 0.24f, gD + 0.8f }, roofTile);
    // ridge beam
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(0, roofY + 3.3f, gZ)),
        { 0.35f, 0.35f, gD + 1.0f }, darkSteel);
   

    //  GAZEBO RAILINGS 
    for (float gz2 : {gZ - gD * 0.5f}) {
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, gY + 1.1f, gz2)), { gW, 0.08f, 0.08f }, steel);
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, gY + 0.62f, gz2)), { gW, 0.06f, 0.06f }, steel);
    }
    for (float px : {-gW * 0.5f, gW * 0.5f}) {
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(px, gY + 1.1f, gZ)), { 0.08f, 0.08f, gD }, steel);
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(px, gY + 0.62f, gZ)), { 0.06f, 0.06f, gD }, steel);
    }
    for (int i = 0; i <= 4; i++) {
        float rx = -gW * 0.5f + (float)i / 4.0f * gW;
        for (float gz2 : {gZ - gD * 0.5f})
            drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(rx, gY + 0.55f, gz2)), { 0.10f, 1.1f, 0.10f }, steel);
    }
    for (int i = 0; i <= 3; i++) {
        float rz = gZ - gD * 0.5f + (float)i / 3.0f * gD;
        for (float px : {-gW * 0.5f, gW * 0.5f})
            drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(px, gY + 0.55f, rz)), { 0.10f, 1.1f, 0.10f }, steel);
    }

    // FINAL RESET 
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));
    s.setInt("blendMode", 0);
}


//  Fountain
void drawFountain(Shader& s, unsigned int vao, glm::vec3 p, float time) {
    // COLORS 
    glm::vec4 stoneColor = { 0.55f, 0.55f, 0.50f, 1.0f };
    glm::vec4 waterColor = { 0.05f, 0.25f, 0.55f, 0.95f }; 

    
    // Bottom Basin 
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p),
        { 6.0f, 0.4f, 6.0f }, stoneColor);

    // Main Center Column
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, 1.5f, 0)),
        { 0.6f, 3.0f, 0.6f }, stoneColor);

    // Middle Bowl 
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, 1.2f, 0)),
        { 4.0f, 0.3f, 4.0f }, stoneColor);

    // Top Bowl 
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, 2.5f, 0)),
        { 2.0f, 0.25f, 2.0f }, stoneColor);

    
    // Bottom Basin Water
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, 0.25f, 0)),
        { 5.2f, 0.1f, 5.2f }, waterColor);

    // Middle Bowl Water
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, 1.35f, 0)),
        { 3.5f, 0.05f, 3.5f }, waterColor);

     
    const int numLayers = 6;
    const int dropsPerRing = 12;
    float speed = 1.2f;

    for (int L = 0; L < numLayers; L++) {
        float t = fmod(time / speed + (float)L / numLayers, 1.0f);
        float accelT = t * t; 

       
        float yTop = 2.5f;
        float yMid = 1.35f;
        float fall1 = yTop - (accelT * (yTop - yMid));
        float rad1 = 0.85f + (t * 0.15f); 

       
        
        float t2 = fmod(t + 0.5f, 1.0f);
        float accelT2 = t2 * t2;
        float yBottom = 0.3f;
        float fall2 = yMid - (accelT2 * (yMid - yBottom));
        float rad2 = 1.8f + (t2 * 0.25f); 

        for (int i = 0; i < dropsPerRing; i++) {
            float angle = ((float)i / dropsPerRing) * 2.0f * 3.14159f;
            float cosA = cosf(angle);
            float sinA = sinf(angle);

            //  Upper Drops
            drawCube(s, vao,
                glm::translate(glm::mat4(1.0f), p + glm::vec3(cosA * rad1, fall1, sinA * rad1)),
                { 0.07f, 0.12f + (t * 0.15f), 0.07f }, waterColor);

            //  Lower Drops
            drawCube(s, vao,
                glm::translate(glm::mat4(1.0f), p + glm::vec3(cosA * rad2, fall2, sinA * rad2)),
                { 0.09f, 0.15f + (t2 * 0.2f), 0.09f }, waterColor);
        }
    }

    //APEX SPOUT 
    float spoutT = fmod(time * 2.0f, 1.0f);
    float spoutY = 2.6f + (sinf(spoutT * 3.14159f) * 0.2f);
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0, spoutY, 0)),
        { 0.15f, 0.15f, 0.15f }, waterColor);
}




//STreets
void drawPath(Shader& s, unsigned int vao,
    glm::vec3 position,
    glm::vec3 size)
{
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), position),
        size,
        { 1.0f, 1.0f, 1.0f, 1.0f },
        true);
}


//Park Gate
void drawParkGate(Shader& s, unsigned int vao, glm::vec3 p, float gateAngle) {
    glm::vec4 metal = { 0.25f, 0.28f, 0.30f, 1.0f };
    glm::vec4 stone = { 0.65f, 0.60f, 0.55f, 1.0f };

    // Left pillar
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(-7.0f, 3.0f, 0)),
        { 2.0f, 6.0f, 2.0f }, stone);
    // Right pillar
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(7.0f, 3.0f, 0)),
        { 2.0f, 6.0f, 2.0f }, stone);
    // Arch
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0.0f, 6.5f, 0)),
        { 16.0f, 1.0f, 1.5f }, metal);

    float rad = glm::radians(gateAngle);

    // Left door
    {
        glm::mat4 m = glm::translate(glm::mat4(1.0f), p + glm::vec3(-6.0f, 3.0f, 0.0f));
        m = glm::rotate(m, -rad, glm::vec3(0, 1, 0));
        m = glm::translate(m, glm::vec3(-3.4f, 0.0f, 0.0f));
        drawCube(s, vao, m, { 6.8f, 5.5f, 0.2f }, metal);
    }

    // Right door 
    {
        glm::mat4 m = glm::translate(glm::mat4(1.0f), p + glm::vec3(6.0f, 3.0f, 0.0f));
        m = glm::rotate(m, rad, glm::vec3(0, 1, 0));
        m = glm::translate(m, glm::vec3(3.4f, 0.0f, 0.0f));
        drawCube(s, vao, m, { 6.8f, 5.5f, 0.2f }, metal);
    }
}

void drawSlide(Shader& s, unsigned int vao, glm::vec3 p, float rot, unsigned int slideTex) {

    glm::mat4 base = glm::rotate(
        glm::translate(glm::mat4(1.0f), p),
        glm::radians(rot + 90.0f), glm::vec3(0.0f, 1.0f, 0.0f)
    );

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, slideTex);

    glm::vec4 metal = { 0.65f, 0.65f, 0.70f, 1.0f };
    glm::vec4 yellow = { 0.95f, 0.75f, 0.10f, 1.0f };
    glm::vec4 white = { 1.0f,  1.0f,  1.0f,  1.0f };

    float rise = 7.0f, run = 12.0f;
    float rampAngle = glm::degrees(atan2(rise, run));
    float rampLen = sqrt(run * run + rise * rise);
    float rampMidZ = run / 2.0f;
    float rampMidY = rise / 2.0f;

    //  LEGS + BRACES + HANDRAILS
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { -1.3f, 3.5f, -2.5f }), { 0.3f, 7.0f, 0.3f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { 1.3f, 3.5f, -2.5f }), { 0.3f, 7.0f, 0.3f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { -1.3f, 0.3f, 12.0f }), { 0.3f, 0.6f, 0.3f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { 1.3f, 0.3f, 12.0f }), { 0.3f, 0.6f, 0.3f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { 0.0f, 2.0f, -2.5f }), { 2.6f, 0.2f, 0.2f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { 0.0f, 5.0f, -2.5f }), { 2.6f, 0.2f, 0.2f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { -1.5f, 8.2f, -3.0f }), { 0.15f, 2.2f, 0.15f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { 1.5f, 8.2f, -3.0f }), { 0.15f, 2.2f, 0.15f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { -1.5f, 8.2f,  0.0f }), { 0.15f, 2.2f, 0.15f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { 1.5f, 8.2f,  0.0f }), { 0.15f, 2.2f, 0.15f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { -1.5f, 9.3f, -1.5f }), { 0.15f, 0.15f, 3.2f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { 1.5f, 9.3f, -1.5f }), { 0.15f, 0.15f, 3.2f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { 0.0f, 9.3f, -3.0f }), { 3.15f, 0.15f, 0.15f }, metal);

    //  LADDER  
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { -1.0f, 3.5f, -3.8f }), { 0.15f, 7.0f, 0.15f }, metal);
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { 1.0f, 3.5f, -3.8f }), { 0.15f, 7.0f, 0.15f }, metal);
    for (int i = 0; i < 5; i++) {
        float ry = 0.8f + i * 1.3f;
        drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { 0.0f, ry, -3.8f }),
            { 2.0f, 0.15f, 0.15f }, metal);
    }

    //  PLATFORM + RAMP
    s.setInt("blendMode", 2);
    glm::vec4 slideColor = { 0.95f, 0.70f, 0.05f, 1.0f };  

    // Platform top
    drawCube(s, vao, base * glm::translate(glm::mat4(1.0f), { 0.0f, 7.1f, -1.5f }),
        { 3.0f, 0.2f, 3.5f }, slideColor, true);

    // Ramp surface
    glm::mat4 rampMat = base
        * glm::translate(glm::mat4(1.0f), { 0.0f, rampMidY, rampMidZ })
        * glm::rotate(glm::mat4(1.0f), glm::radians(rampAngle), { 1.0f, 0.0f, 0.0f });
    drawCube(s, vao, rampMat, { 2.8f, 0.15f, rampLen }, slideColor, true);

    // Side rails
    glm::mat4 railLMat = base
        * glm::translate(glm::mat4(1.0f), { -1.4f, rampMidY + 0.5f, rampMidZ })
        * glm::rotate(glm::mat4(1.0f), glm::radians(rampAngle), { 1.0f, 0.0f, 0.0f });
    drawCube(s, vao, railLMat, { 0.15f, 0.8f, rampLen }, slideColor, true);

    glm::mat4 railRMat = base
        * glm::translate(glm::mat4(1.0f), { 1.4f, rampMidY + 0.5f, rampMidZ })
        * glm::rotate(glm::mat4(1.0f), glm::radians(rampAngle), { 1.0f, 0.0f, 0.0f });
    drawCube(s, vao, railRMat, { 0.15f, 0.8f, rampLen }, slideColor, true);

    //  RESET 
    s.setInt("blendMode", 0);
    glBindTexture(GL_TEXTURE_2D, 0);
}


//  Ferris Wheel
void drawFerrisWheel(Shader& s, unsigned int vao, float time, glm::vec3 p) {

    // colours 
    glm::vec4 steelCol = { 0.55f, 0.55f, 0.58f, 1.0f };
    glm::vec4 gondolaCol = { 0.85f, 0.22f, 0.22f, 1.0f };
    glm::vec4 white = { 1.0f,  1.0f,  1.0f,  1.0f };

    const float wheelHeight = 16.0f;   
    const float spokeRadius = 11.0f;   
    const float legSpread = 8.0f;   
    const int   numSpokes = 12;     

    glm::vec3 axlePos = p + glm::vec3(0.0f, wheelHeight, 0.0f);
    glm::mat4 axleMat = glm::translate(glm::mat4(1.0f), axlePos);

    //  metal texture 
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_metalTex);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));

    //  A FRAME LEGS 
   
    for (int side : {-1, 1}) {
        for (int depth : {-1, 1}) {
            glm::vec3 foot = p + glm::vec3(side * legSpread, 0.0f, depth * 1.5f);
            glm::vec3 mid = (foot + axlePos) * 0.5f;
            float     len = glm::length(axlePos - foot);
            // angle to tilt leg toward axle
            float     tiltZ = atan2(axlePos.x - foot.x, axlePos.y - foot.y);
            float     tiltX = atan2(axlePos.z - foot.z, axlePos.y - foot.y);

            glm::mat4 legM = glm::translate(glm::mat4(1.0f), mid);
            legM = glm::rotate(legM, tiltZ, glm::vec3(0, 0, 1));
            legM = glm::rotate(legM, -tiltX, glm::vec3(1, 0, 0));
            drawCube(s, vao, legM, { 0.6f, len, 0.6f }, white, true);
        }
    }

    //  HORIZONTAL CROSS BRACES  
    for (float frac : {0.25f, 0.50f, 0.75f , 1.0f}) {
        glm::vec3 bracePos = p + glm::vec3(0, wheelHeight * frac, 0);
        float     bw = legSpread * 2.0f * (.8f + frac * 0.4f);
        // front brace
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), bracePos + glm::vec3(0, 0, -1.5f)),
            { bw, 0.4f, 0.4f }, white, true);
        // back brace
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), bracePos + glm::vec3(0, 0, 1.5f)),
            { bw, 0.4f, 0.4f }, white, true);
        
    }

    // AXLE HUB 
    drawCube(s, vao, axleMat, { 2.0f, 2.0f, 3.2f }, white, true);

    //  OUTER RIM 
    glm::mat4 wheelRot = glm::rotate(axleMat, time * 0.30f, { 0, 0, 1 });
    for (int i = 0; i < numSpokes; i++) {
        float a1 = glm::radians(i * 360.0f / numSpokes);
        float a2 = glm::radians((i + 1) * 360.0f / numSpokes);

        glm::vec3 p1 = glm::vec3(cos(a1) * spokeRadius, sin(a1) * spokeRadius, 0);
        glm::vec3 p2 = glm::vec3(cos(a2) * spokeRadius, sin(a2) * spokeRadius, 0);
        glm::vec3 rimMid = (p1 + p2) * 0.5f;
        float     rimLen = glm::length(p2 - p1) * 1.02f;   // slight overlap
        float     rimAng = atan2(p2.y - p1.y, p2.x - p1.x);

        // rim segment
        glm::mat4 rimM = wheelRot//axleMat
            * glm::translate(glm::mat4(1.0f), rimMid)
            * glm::rotate(glm::mat4(1.0f), rimAng, { 0, 0, 1 });
        drawCube(s, vao, rimM, { rimLen, 0.55f, 0.55f }, white, true);
    }

    //SPOKES
    for (int i = 0; i < numSpokes; i++) {
        float     angle = glm::radians(i * 360.0f / numSpokes);
        glm::mat4 spokeR = glm::rotate(wheelRot, angle, { 0, 0, 1 });
        glm::mat4 spokeT = glm::translate(spokeR, { spokeRadius * 0.5f, 0.0f, 0.0f });
        drawCube(s, vao, spokeT, { spokeRadius, 0.25f, 0.30f }, white, true);
    }

    // GONDOLAS
    glBindTexture(GL_TEXTURE_2D, g_gondolaTex);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));

    for (int i = 0; i < numSpokes; i++) {
        float     angle = glm::radians(i * 360.0f / numSpokes);
        glm::mat4 spokeR = glm::rotate(wheelRot, angle, { 0, 0, 1 });

        // gondola at spoke tip
        glm::mat4 gondBase = glm::translate(spokeR, { spokeRadius, 0.0f, 0.0f });
        // Counter rotate 
        float     totalAngle = time * 0.3f + angle;
        gondBase = glm::rotate(gondBase, -totalAngle, { 0, 0, 1 });
        //below the rim
        gondBase = glm::translate(gondBase, { 0.0f, -1.2f, 0.0f });

        // Gondola body
        drawCube(s, vao, gondBase, { 2.2f, 1.8f, 1.4f }, white, true);

        // Gondola roof 
        glm::mat4 roofM = glm::translate(gondBase, glm::vec3(0, 1.1f, 0));
        drawCube(s, vao, roofM, { 2.4f, 0.25f, 1.6f }, { 0.2f, 0.2f, 0.22f, 1.0f }, false);

        // bar from rim to gondola roof
        glm::mat4 barM = glm::translate(spokeR, { spokeRadius, -0.5f, 0.0f });
        barM = glm::rotate(barM, -totalAngle, { 0, 0, 1 });
        drawCube(s, vao, barM, { 0.15f, 1.0f, 0.15f }, steelCol, false);
    }

    glBindTexture(GL_TEXTURE_2D, 0);
}



void drawProperCone(Shader& s, glm::vec3 center, float radius, float height,
    glm::vec4 color, bool textured, int sectors)
{
    std::vector<float>        vertices;
    std::vector<unsigned int> indices;

    float sectorStep = 2.0f * glm::pi<float>() / sectors;

    //  VERTICES 

    // Apex-vertex 0
    // position
    vertices.push_back(0.0f);       // x
    vertices.push_back(height);     // y  
    vertices.push_back(0.0f);       // z
    // normal 
    vertices.push_back(0.0f);
    vertices.push_back(1.0f);
    vertices.push_back(0.0f);
    // uv
    vertices.push_back(0.5f);       // u center
    vertices.push_back(1.0f);       // v top

    // Base ring vertices 
    for (int i = 0; i <= sectors; i++) {
        float angle = i * sectorStep;
        float x = radius * cosf(angle);
        float z = radius * sinf(angle);

        // position
        vertices.push_back(x);
        vertices.push_back(0.0f);   
        vertices.push_back(z);

        // normal 
        float len = sqrtf(height * height + radius * radius);
        vertices.push_back(x / len * height / len);
        vertices.push_back(radius / len);
        vertices.push_back(z / len * height / len);

        // uv 
        vertices.push_back((float)i / sectors);  // u
        vertices.push_back(0.0f);                // v 
    }

    // Base center
    int baseCenterIdx = (int)(vertices.size() / 8);
    vertices.push_back(0.0f);   // x
    vertices.push_back(0.0f);   // y
    vertices.push_back(0.0f);   // z
    vertices.push_back(0.0f);   // nx
    vertices.push_back(-1.0f);  // ny 
    vertices.push_back(0.0f);   // nz
    vertices.push_back(0.5f);   // u
    vertices.push_back(0.5f);   // v

    

    // Side faces
    for (int i = 1; i <= sectors; i++) {
        indices.push_back(0);       // apex
        indices.push_back(i);       // base[i]
        indices.push_back(i + 1);   // base[i+1]
    }

    // Base cap
    for (int i = 1; i <= sectors; i++) {
        indices.push_back(baseCenterIdx);
        indices.push_back(i + 1);
        indices.push_back(i);
    }

    // Upload to GPU
    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
        vertices.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
        indices.data(), GL_DYNAMIC_DRAW);

    // position  — location 0
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // normal    — location 1
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // texcoord  — location 2
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    //  Uniforms
    glm::mat4 model = glm::translate(glm::mat4(1.0f), center);
    s.setMat4("model", model);
    s.setVec4("objectColor", color);
    s.setBool("useTexture", textured);

    // Draw 
    glDrawElements(GL_TRIANGLES, (unsigned int)indices.size(), GL_UNSIGNED_INT, 0);

    // Cleanup
    glBindVertexArray(0);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}



void drawHut(Shader& s, unsigned int vao, glm::vec3 p,
    unsigned int wallTex, unsigned int roofTex)
{
    glm::vec4 white = { 1.0f, 1.0f, 1.0f, 1.0f };

    float W = 10.0f;   // hut width  
    float D = 10.0f;   // hut depth  
    float H = 5.0f;    // wall height
    float T = 0.4f;    // wall thickness
    float doorW = 3.0f;    // door 
    float doorH = 3.5f;    // door opening height

    // WALLS
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, wallTex);
    s.setVec2("texScale", glm::vec2(0.3f, 0.3f));
    s.setInt("blendMode", 0);

    // BACK wall
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p ),{ 0.5f, 25, 0.5f }, white, true);

   
    glm::vec4 warmWood = { 0.62f, 0.38f, 0.14f, 1.0f };   
    glm::vec4 darkMetal = { 0.22f, 0.22f, 0.25f, 1.0f };  
    glm::vec4 seatTan = { 0.75f, 0.52f, 0.25f, 1.0f };
    

    //  CHairs and Tabls 
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, wallTex);
    s.setVec2("texScale", glm::vec2(0.3f, 0.3f));
    s.setInt("blendMode", 0);

    drawCafeSet(s, vao,p,warmWood, seatTan, darkMetal, g_fenceTex);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, wallTex);

    // CONE ROOF — real triangle mesh
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, roofTex);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));
    s.setInt("blendMode", 0);
    drawProperCone(s,
        p + glm::vec3(0.0f, H+3.5f, 0.0f),  // base center at top of walls
        W * 0.75f,                       // radius — overhangs walls
        5.0f,                            // height of cone
        white,                           
        true,                            // textured
        36);                             // 36 sectors 

    
    

    glBindTexture(GL_TEXTURE_2D, 0);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));
    s.setInt("blendMode", 0);
}


// ---------------------------------------------------------------
//  Restaurant
// ---------------------------------------------------------------

// Round table top
static void drawRoundTableTop(Shader& s, unsigned int vao,
    glm::vec3 center, float radius, glm::vec4 color,
    unsigned int tex, int segs = 18)
{
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));
    float step = 2.0f * glm::pi<float>() / segs;

    //  center 
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), center),
        { radius * 4.8f, 0.30f, radius * 4.8f }, color, true);
    glBindTexture(GL_TEXTURE_2D, 0);
}

// Tapered pedestal leg
static void drawPedestalLeg(Shader& s, unsigned int vao,
    glm::vec3 base, float h, glm::vec4 col)
{
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), base + glm::vec3(0, h * 0.15f, 0)),
        { 0.96f, h * 0.30f, 0.96f }, col);
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), base + glm::vec3(0, h * 0.55f, 0)),
        { 0.66f, h * 0.50f, 0.66f }, col);
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), base + glm::vec3(0, h * 0.88f, 0)),
        { 0.42f, h * 0.24f, 0.42f }, col);
    // foot disc
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), base + glm::vec3(0, 0.18f, 0)),
        { 1.65f, 0.18f, 1.65f }, col);
}

// Cafe chair
static void drawCafeChairV2(Shader& s, unsigned int vao,
    glm::vec3 p, float facingAngleDeg,
    glm::vec4 seatCol, glm::vec4 metalCol,
    unsigned int woodTex)
{
    glm::mat4 base = glm::rotate(
        glm::translate(glm::mat4(1.0f), p),
        glm::radians(facingAngleDeg), glm::vec3(0, 1, 0));

    // legs 
    for (float lx : {-0.90f, 0.90f})
        for (float lz : {-0.90f, 0.90f})
            drawCube(s, vao,
                base * glm::translate(glm::mat4(1.0f), { lx, 0.72f, lz }),
                { 0.27f, 1.44f, 0.27f }, metalCol);

    // seat
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, woodTex);
    s.setVec2("texScale", glm::vec2(0.5f, 0.5f));
    drawCube(s, vao,
        base * glm::translate(glm::mat4(1.0f), { 0.0f, 1.50f, 0.0f }),
        { 1.95f, 0.27f, 1.95f }, seatCol, true);
    glBindTexture(GL_TEXTURE_2D, 0);

    // backrest
    drawCube(s, vao,
        base * glm::translate(glm::mat4(1.0f), { 0.0f, 2.25f, -0.90f }),
        { 1.95f, 0.36f, 0.21f }, seatCol, true);
    drawCube(s, vao,
        base * glm::translate(glm::mat4(1.0f), { 0.0f, 3.06f, -0.90f }),
        { 1.95f, 0.36f, 0.21f }, seatCol, true);
    for (float lx : {-0.81f, 0.81f})
        drawCube(s, vao,
            base * glm::translate(glm::mat4(1.0f), { lx, 2.34f, -0.90f }),
            { 0.21f, 1.95f, 0.21f }, metalCol);

    // arm rests
    drawCube(s, vao,
        base * glm::translate(glm::mat4(1.0f), { -1.05f, 2.04f, 0.0f }),
        { 0.21f, 0.21f, 1.80f }, metalCol);
    drawCube(s, vao,
        base * glm::translate(glm::mat4(1.0f), { 1.05f, 2.04f, 0.0f }),
        { 0.21f, 0.21f, 1.80f }, metalCol);
}
// Full table + 4 chairs
static void drawCafeSet(Shader& s, unsigned int vao,
    glm::vec3 center, glm::vec4 tableCol,
    glm::vec4 seatCol, glm::vec4 metalCol,
    unsigned int woodTex)
{
    float tableH = 2.6f;
    float tableR = 1.5f;
    float chairDist = tableR + 3.95f;

    // pedestal
    drawPedestalLeg(s, vao, center, tableH, metalCol);

    // round top
    drawRoundTableTop(s, vao, center + glm::vec3(0, tableH, 0),
        tableR, tableCol, woodTex);

    // 4 chairs 
    
    struct { float dx, dz, angle; } cp[4] = {
        {  0,       +chairDist,  180.0f },   // South chair 
        {  0,       -chairDist,    0.0f },   // North chair 
        { +chairDist,  0,        270.0f },   // East  chair 
        { -chairDist,  0,         90.0f },   // West  chair 
    };
    for (auto& c : cp)
        drawCafeChairV2(s, vao,
            center + glm::vec3(c.dx, 0, c.dz), c.angle,
            seatCol, metalCol, woodTex);
}

// String light 
static void drawStringLightsV2(Shader& s, unsigned int vao,
    glm::vec3 a, glm::vec3 b,
    float wireY, int nBulbs, float time,
    glm::vec4 wireCol)
{
    glm::vec4 hookCol = { 0.20f, 0.20f, 0.22f, 1.0f };

    // Anchor hook
    glm::vec3 hookA = { a.x, wireY, a.z };
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), hookA),
        { 0.18f, 0.18f, 0.18f }, hookCol);
    // Anchor hook 
    glm::vec3 hookB = { b.x, wireY, b.z };
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), hookB),
        { 0.18f, 0.18f, 0.18f }, hookCol);


    // bulb positions 
    std::vector<glm::vec3> pts;
    pts.push_back(hookA);
    for (int i = 0; i < nBulbs; i++) {
        float t = (float)(i + 1) / (nBulbs + 1);
        glm::vec3 bp = a + (b - a) * t;
        bp.y = wireY - 0.35f;
        pts.push_back(bp);
    }
    pts.push_back(hookB);

    //  wire
    for (int i = 0; i < (int)pts.size() - 1; i++) {
        glm::vec3 p1 = pts[i];
        glm::vec3 p2 = pts[i + 1];
        glm::vec3 mid = (p1 + p2) * 0.5f;
        float segLen = glm::length(p2 - p1);

        // angle in XZ plane
        float angY = atan2f(p2.x - p1.x, p2.z - p1.z);
        // tilt angle
        float dxz = glm::length(glm::vec2(p2.x - p1.x, p2.z - p1.z));
        float angX = atan2f(p2.y - p1.y, dxz);

        glm::mat4 wm = glm::translate(glm::mat4(1.0f), mid);
        wm = glm::rotate(wm, angY, glm::vec3(0, 1, 0));
        wm = glm::rotate(wm, -angX, glm::vec3(1, 0, 0));
        drawCube(s, vao, wm, { 0.04f, 0.04f, segLen }, wireCol);
    }

    //  bulbs 
    for (int i = 1; i < (int)pts.size() - 1; i++) {
        glm::vec3 bp = pts[i];
        int bi = i - 1;
        float bright = 0.60f + 0.40f * sinf(time * 2.8f + bi * 1.4f);
        glm::vec4 glow = { bright, bright * 0.88f, bright * 0.42f, 1.0f };

        // socket 
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), bp + glm::vec3(0, 0.20f, 0)),
            { 0.10f, 0.22f, 0.10f }, hookCol);
        // bulb body
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), bp),
            { 0.22f, 0.28f, 0.22f }, glow);
        // bulb tip 
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), bp + glm::vec3(0, -0.18f, 0)),
            { 0.12f, 0.14f, 0.12f }, glow);
        
        glm::vec4 halo = { bright * 0.45f, bright * 0.40f, 0.08f, 1.0f };
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), bp + glm::vec3(0, -0.28f, 0)),
            { 0.10f, 0.10f, 0.10f }, halo);
    }
}

// Pendant lamp 
static void drawPendantLamp(Shader& s, unsigned int vao,
    glm::vec3 pos, float time, float phase)
{
    glm::vec4 black = { 0.12f, 0.12f, 0.12f, 1.0f };
    float bright = 0.7f + 0.3f * sinf(time * 1.5f + phase);
    glm::vec4 glow = { bright, bright * 0.88f, bright * 0.5f, 1.0f };

    // cord
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), pos + glm::vec3(0, 0.5f, 0)),
        { 0.05f, 1.0f, 0.05f }, black);
    // dome shade 
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), pos),
        { 0.70f, 0.55f, 0.70f }, black);
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), pos + glm::vec3(0, -0.30f, 0)),
        { 0.55f, 0.10f, 0.55f }, black);
    
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), pos + glm::vec3(0, -0.38f, 0)),
        { 0.42f, 0.06f, 0.42f }, glow);
}

// Display counter 
static void drawDisplayCounter(Shader& s, unsigned int vao,
    glm::vec3 p, float W, float D, float H,
    glm::vec4 woodCol, glm::vec4 glassCol,
    unsigned int woodTex)
{
    // wooden base
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, woodTex);
    s.setVec2("texScale", glm::vec2(2.0f, 0.5f));
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(W * 0.5f, H * 0.25f, D * 0.5f)),
        { W, H * 0.5f, D }, woodCol, true);
    glBindTexture(GL_TEXTURE_2D, 0);

    // glass sides
    // front glass
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(W * 0.5f, H * 0.75f, D - 0.06f)),
        { W, H * 0.5f, 0.08f }, glassCol);
    // back glass
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(W * 0.5f, H * 0.75f, 0.06f)),
        { W, H * 0.5f, 0.08f }, glassCol);
    // left glass
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(0.06f, H * 0.75f, D * 0.5f)),
        { 0.08f, H * 0.5f, D }, glassCol);
    // right glass
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(W - 0.06f, H * 0.75f, D * 0.5f)),
        { 0.08f, H * 0.5f, D }, glassCol);
    // top glass
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(W * 0.5f, H + 0.04f, D * 0.5f)),
        { W, 0.08f, D }, glassCol);

    // metal frame strips 
    glm::vec4 steel = { 0.70f, 0.70f, 0.72f, 1.0f };
    for (float fx : {0.0f, W}) {
        drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(fx, H * 0.75f, D * 0.5f)),
            { 0.10f, H * 0.55f, D + 0.1f }, steel);
    }


    // logo circle on front
    glm::vec4 logoRing = { 0.90f, 0.72f, 0.10f, 1.0f };
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(W * 0.5f, H * 0.22f, D + 0.05f)),
        { 1.20f, 1.20f, 0.10f }, logoRing);
    drawCube(s, vao, glm::translate(glm::mat4(1.0f), p + glm::vec3(W * 0.5f, H * 0.22f, D + 0.10f)),
        { 0.90f, 0.90f, 0.08f }, { 0.20f, 0.05f, 0.05f, 1.0f });

}

// Wall shelves with bottles
static void drawWallShelves(Shader& s, unsigned int vao,
    glm::vec3 p, float W, float startY,
    glm::vec4 woodCol, unsigned int woodTex)
{
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, woodTex);
    s.setVec2("texScale", glm::vec2(2.0f, 0.3f));

    for (int sh = 0; sh < 3; sh++) {
        float sy = startY + sh * 1.4f;
        // shelf board
        drawCube(s, vao,
            glm::translate(glm::mat4(1.0f), p + glm::vec3(W * 0.5f, sy, 0.15f)),
            { W, 0.12f, 0.30f }, woodCol, true);
       
        drawCube(s, vao,
            glm::translate(glm::mat4(1.0f), p + glm::vec3(0.2f, sy - 0.35f, 0.08f)),
            { 0.10f, 0.70f, 0.18f }, woodCol, true);
       
        drawCube(s, vao,
            glm::translate(glm::mat4(1.0f), p + glm::vec3(W - 0.2f, sy - 0.35f, 0.08f)),
            { 0.10f, 0.70f, 0.18f }, woodCol, true);
    }
    glBindTexture(GL_TEXTURE_2D, 0);

    // bottles
    glm::vec4 bottleColors[] = {
        {0.15f,0.35f,0.15f,1}, {0.70f,0.65f,0.55f,1},
        {0.50f,0.20f,0.10f,1}, {0.80f,0.80f,0.75f,1},
        {0.20f,0.25f,0.50f,1},
    };
    for (int sh = 0; sh < 3; sh++) {
        float sy = startY + sh * 1.4f + 0.35f;
        for (int bi = 0; bi < 5; bi++) {
            float bx = 0.5f + bi * (W / 5.5f);
            glm::vec4 bc = bottleColors[bi % 5];
            // bottle body
            drawCube(s, vao,
                glm::translate(glm::mat4(1.0f), p + glm::vec3(bx, sy + 0.4f, 0.12f)),
                { 0.22f, 0.80f, 0.22f }, bc);
            // bottle neck
            drawCube(s, vao,
                glm::translate(glm::mat4(1.0f), p + glm::vec3(bx, sy + 0.95f, 0.12f)),
                { 0.10f, 0.30f, 0.10f }, bc);
        }
    }
}



// ================================================================
//  MAIN CAFE FUNCTION
// ================================================================
void drawCafe(Shader& s, unsigned int vao, glm::vec3 p, float time)
{

    glm::vec4 white = { 1.0f, 1.0f, 1.0f, 1.0f };
    glm::vec4 creamWall = { 0.94f, 0.90f, 0.82f, 1.0f };
    glm::vec4 darkRoof = { 0.20f, 0.16f, 0.12f, 1.0f };
    glm::vec4 warmWood = { 0.62f, 0.38f, 0.14f, 1.0f };
    glm::vec4 darkWood = { 0.35f, 0.20f, 0.08f, 1.0f };
    glm::vec4 darkMetal = { 0.22f, 0.22f, 0.25f, 1.0f };
    glm::vec4 steel = { 0.70f, 0.70f, 0.72f, 1.0f };
    glm::vec4 wireCol = { 0.12f, 0.12f, 0.12f, 1.0f };
    glm::vec4 glassTint = { 0.55f, 0.78f, 0.88f, 0.6f };
    glm::vec4 seatTan = { 0.75f, 0.52f, 0.25f, 1.0f };
    glm::vec4 floorCol = { 0.88f, 0.83f, 0.74f, 1.0f };

  
    const float wallH = 11.76f;   
    const float wallT = 0.49f;    
    const float roofEx = 0.77f;    

    // Wing A:
    const float WA_W = 35.28f;    
    const float WA_D = 19.60f;   

    // Wing 
    const float WB_W = 19.60f;    
    const float WB_D = 35.28f;   

   

    // ================================================================
    //  WING A 
    // ================================================================

    // FLOOR
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(3.0f, 2.0f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.5f, 0.04f, -WA_D * 0.5f)),
        { WA_W, 0.08f, WA_D }, floorCol, true);

    // BACK WALL 
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(3.5f, 1.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.5f, wallH * 0.5f, -WA_D + wallT * 0.5f)),
        { WA_W, wallH, wallT }, creamWall, true);

    // RIGHT WALL
    glBindTexture(GL_TEXTURE_2D, brick);
    s.setVec2("texScale", glm::vec2(3.5f, 1.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W + wallT * 0.5f, wallH * 0.5f, -WA_D * 0.5f)),
        { wallT, wallH, WA_D }, creamWall, true);

    // LEFT WALL o
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-wallT * 0.5f, wallH * 0.5f, -WA_D * 0.5f)),
        { wallT, wallH, WA_D }, creamWall, true);

    // FRONT WALL
   
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, brick);
    s.setVec2("texScale", glm::vec2(2.0f, 0.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.5f, 0.10f, wallT * 0.5f)),
        { WA_W, 0.14f, wallT * 2.0f }, { 0.65f, 0.60f, 0.55f, 1.0f }, true);

    // Entrance pillars 
    glBindTexture(GL_TEXTURE_2D, brick);
    s.setVec2("texScale", glm::vec2(0.5f, 1.5f));
    // Right pillar 
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-0.55f, wallH * 0.5f, 0.0f)),
        { 1.1f, wallH, 1.1f }, creamWall, true);
    // Left pillar 
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W + 0.55f, wallH * 0.5f, 0.0f)),
        { 1.1f, wallH, 1.1f }, creamWall, true);

    // Beam 
    glBindTexture(GL_TEXTURE_2D, g_fenceTex);
    s.setVec2("texScale", glm::vec2(4.0f, 0.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.5f, wallH - 0.35f, 0.0f)),
        { WA_W, 0.70f, 0.90f }, darkWood, true);

    // CEILING
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(3.0f, 2.0f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.5f, wallH - 0.12f, -WA_D * 0.5f)),
        { WA_W, 0.24f, WA_D }, { 0.92f, 0.90f, 0.87f, 1.0f }, true);

    // ROOF slab
    glBindTexture(GL_TEXTURE_2D, g_barkTex);
    s.setVec2("texScale", glm::vec2(4.0f, 2.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.5f, wallH + 0.30f, -WA_D * 0.5f)),
        { WA_W + roofEx * 2, 0.60f, WA_D + roofEx * 2 }, darkRoof, true);

    // Roof trim
    glBindTexture(GL_TEXTURE_2D, g_metalTex);
    s.setVec2("texScale", glm::vec2(4.0f, 0.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.5f, wallH + 0.62f, roofEx * 0.5f)),
        { WA_W + roofEx * 2, 0.40f, 0.20f }, darkMetal, true);
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.5f, wallH + 0.62f, -WA_D - roofEx * 0.5f)),
        { WA_W + roofEx * 2, 0.40f, 0.20f }, darkMetal, true);

 

    // Back wall
    glBindTexture(GL_TEXTURE_2D, g_fenceTex);
    s.setVec2("texScale", glm::vec2(3.0f, 0.3f));
    for (int sl = 0; sl < 8; sl++) {
        float sy = 0.3f + sl * 0.85f;
        drawCube(s, vao,
            glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.5f, sy, -WA_D + wallT + 0.08f)),
            { WA_W - 0.2f, 0.60f, 0.10f }, warmWood, true);
    }

    // Wall shelves 
    drawWallShelves(s, vao,
        p + glm::vec3(-WA_W + 1.0f, 0, -WA_D + wallT + 0.15f),
        WA_W * 0.55f, 3.5f, warmWood, g_fenceTex);

    // Display counter
    drawDisplayCounter(s, vao,
        p + glm::vec3(-WA_W * 0.5f - 2.2f, 0.0f, -8.5f),
        5.60f * 2.5f, 1.80f * 2.5f, 1.50f * 2.5f,  
        warmWood, glassTint, g_fenceTex);

    // Pendant lamps 
    for (int li = 0; li < 3; li++) {
        float lx = -5.0f - li * 5.5f;
        drawPendantLamp(s, vao,
            p + glm::vec3(lx, wallH - 1.8f, -WA_D * 0.5f),
            time, li * 1.2f);
    }

    // Spot lights 
    glm::vec4 spotGlow = { 0.95f, 0.95f, 0.85f, 1.0f };
    for (int si = 0; si < 3; si++)
        for (int sj = 0; sj < 2; sj++) {
            float sx = -3.0f - si * 7.0f;
            float sz = -3.5f - sj * 5.5f;
            drawCube(s, vao,
                glm::translate(glm::mat4(1.0f), p + glm::vec3(sx, wallH - 0.25f, sz)),
                { 0.40f, 0.10f, 0.40f }, spotGlow);
        }

    // TV 
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.75f, wallH * 0.72f, -WA_D + wallT + 0.22f)),
        { 4.5f, 2.8f, 0.18f }, { 0.08f, 0.08f, 0.08f, 1.0f });
    // screen glow
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.75f, wallH * 0.72f, -WA_D + wallT + 0.28f)),
        { 4.2f, 2.5f, 0.06f }, { 0.15f, 0.20f, 0.50f, 1.0f });

    // ================================================================
    //  WING B — side room
    // ================================================================

  
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(0.5f, 1.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-0.55f, wallH * 0.5f, WB_D - 0.55f)),
        { 1.1f, wallH, 1.1f }, creamWall, true);
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WB_W + 0.55f, wallH * 0.5f, WB_D - 0.55f)),
        { 1.1f, wallH, 1.1f }, creamWall, true);
    glBindTexture(GL_TEXTURE_2D, g_fenceTex);
    s.setVec2("texScale", glm::vec2(2.0f, 0.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WB_W * 0.5f, wallH - 0.35f, WB_D - 0.55f)),
        { WB_W, 0.70f, 0.90f }, darkWood, true);
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(2.0f, 1.5f));

    // Outer wall 
    glBindTexture(GL_TEXTURE_2D, brick);
    s.setVec2("texScale", glm::vec2(0.5f, 1.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WB_W + 0.55f, wallH * 0.5f, 0.55f)),
        { 1.1f, wallH, 1.1f }, creamWall, true);
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WB_W + 0.55f, wallH * 0.5f, WB_D - 0.55f)),
        { 1.1f, wallH, 1.1f }, creamWall, true);
    glBindTexture(GL_TEXTURE_2D, g_fenceTex);
    s.setVec2("texScale", glm::vec2(0.5f, 3.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WB_W + 0.55f, wallH - 0.35f, WB_D * 0.5f)),
        { 0.90f, 0.70f, WB_D }, darkWood, true);
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(2.0f, 1.5f));

    // FRONT WALL of Wing B
    glBindTexture(GL_TEXTURE_2D, brick);
    s.setVec2("texScale", glm::vec2(0.5f, 1.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WB_W * 0.5f, wallH * 0.5f, 0.55f)),
        { 1.1f, wallH, 1.1f }, creamWall, true);

    // Inner wall of Wing B 
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-wallT * 0.5f, wallH * 0.5f, WB_D * 0.5f)),
        { wallT, wallH, WB_D }, creamWall, true);

    // Wing B Ceiling
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(2.0f, 3.0f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WB_W * 0.5f, wallH - 0.12f, WB_D * 0.5f)),
        { WB_W, 0.24f, WB_D }, { 0.92f, 0.90f, 0.87f, 1.0f }, true);

    // Wing B Roof
    glBindTexture(GL_TEXTURE_2D, g_barkTex);
    s.setVec2("texScale", glm::vec2(2.0f, 3.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WB_W * 0.5f, wallH + 0.30f, WB_D * 0.5f)),
        { WB_W + roofEx * 2, 0.60f, WB_D + roofEx * 2 }, darkRoof, true);

 

    // Wing B pendant lamps
    for (int li = 0; li < 2; li++) {
        float lz = 4.5f + li * 8.0f;
        drawPendantLamp(s, vao,
            p + glm::vec3(-WB_W * 0.5f, wallH - 1.8f, lz),
            time, li * 1.8f + 3.0f);
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));

    
    //  OUTDOOR SEATING AREA
    

    // Patio floor
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(3.0f, 1.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.5f, -0.02f, 5.0f)),
        { WA_W, 0.09f, 10.0f }, { 0.80f, 0.76f, 0.68f, 1.0f }, true);
    glBindTexture(GL_TEXTURE_2D, 0);

    // Patio border 
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_stoneTex);
    s.setVec2("texScale", glm::vec2(3.5f, 0.5f));
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W * 0.5f, 0.45f, 10.2f)),
        { WA_W, 0.90f, 0.35f }, { 0.65f, 0.60f, 0.54f, 1.0f }, true);
    drawCube(s, vao,
        glm::translate(glm::mat4(1.0f), p + glm::vec3(-WA_W + 0.18f, 0.45f, 5.0f)),
        { 0.35f, 0.90f, 10.0f }, { 0.65f, 0.60f, 0.54f, 1.0f }, true);
    glBindTexture(GL_TEXTURE_2D, 0);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));

    // 2 TABLE 
    struct TPos { float x, z; } tpos[2] = {
        { -11.0f,  21.5f },
        { -27.5f, 3.5f },
    };
    for (auto& tp : tpos)
        drawCafeSet(s, vao,
            p + glm::vec3(tp.x, 0.0f, tp.z),
            warmWood, seatTan, darkMetal, g_fenceTex);

   
    //  TWINKLING STRING 
   
    float postH = 8.2f;
    float lightY = p.y + postH;

    // 4 light posts at patio corners
    glm::vec4 postCol = { 0.18f, 0.18f, 0.20f, 1.0f };
    struct LPost { float x, z; } lp[4] = {
        { -0.4f,       0.4f  },
        { -WA_W + 0.4f, 0.4f },
        { -0.4f,       10.0f },
        { -WA_W + 0.4f, 10.0f },
    };
    for (auto& pp : lp) {
        // pole
        drawCube(s, vao,
            glm::translate(glm::mat4(1.0f), p + glm::vec3(pp.x, postH * 0.5f, pp.z)),
            { 0.20f, postH, 0.20f }, postCol);
        // cap
        drawCube(s, vao,
            glm::translate(glm::mat4(1.0f), p + glm::vec3(pp.x, postH + 0.15f, pp.z)),
            { 0.32f, 0.20f, 0.32f }, postCol);
    }

    // Wires
    glm::vec3 lp0 = p + glm::vec3(lp[0].x, 0, lp[0].z);
    glm::vec3 lp1 = p + glm::vec3(lp[1].x, 0, lp[1].z);
    glm::vec3 lp2 = p + glm::vec3(lp[2].x, 0, lp[2].z);
    glm::vec3 lp3 = p + glm::vec3(lp[3].x, 0, lp[3].z);

    drawStringLightsV2(s, vao, lp0, lp1, lightY, 10, time, wireCol);   // front
    drawStringLightsV2(s, vao, lp2, lp3, lightY, 10, time + 0.5f, wireCol);   // back
    drawStringLightsV2(s, vao, lp0, lp2, lightY, 5, time + 1.0f, wireCol);   // right side
    drawStringLightsV2(s, vao, lp1, lp3, lightY, 5, time + 1.5f, wireCol);   // left side
    // diagonal cross
    drawStringLightsV2(s, vao, lp0, lp3, lightY - 0.25f, 12, time + 0.7f, wireCol);
    drawStringLightsV2(s, vao, lp1, lp2, lightY - 0.25f, 12, time + 1.2f, wireCol);

    // FINAL RESET
    glBindTexture(GL_TEXTURE_2D, 0);
    s.setVec2("texScale", glm::vec2(1.0f, 1.0f));
    s.setInt("blendMode", 0);
}


#include "program.h"

void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
void mouseCallback(GLFWwindow* window, double xpos, double ypos);
bool isKeyPressedOnce(int key);
bool isMouseButtonPressedOnce(int button);

Button tempButton = {
    Texture(),
    Texture(),
    Texture(),
    glm::vec2(20.0f, 20.0f),
    glm::vec2(200.0f, 50.0f),
    false,
    false,
};

Program::Program() : window(800, 600, "OpenGL Window") {

}

Program::~Program() {

}

bool Program::initialize() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);    

    if (!window.initialize()) {
        std::cerr << "Failed to create window" << std::endl;
        return false;
    }

    glfwMakeContextCurrent(window.getHandle());

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    glfwSetKeyCallback(window.getHandle(), keyboardCallback);
    glfwSetCursorPosCallback(window.getHandle(), mouseCallback);
    glfwSetWindowUserPointer(window.getHandle(), this);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    simShader.compileShader("../shaders/shader.vert", "../shaders/shader.frag");
    renderer.initialize();

    simShader.useShader();
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
    int projectionLoc = glGetUniformLocation(simShader.getShaderProgram(), "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glm::mat4 view = glm::mat4(1.0f);
    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -5.0f));
    int viewLoc = glGetUniformLocation(simShader.getShaderProgram(), "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    guiShader.compileShader("../shaders/gui.vert", "../shaders/gui.frag");
    guiRenderer.initialize();

    guiShader.useShader();
    projection = glm::ortho(0.0f, 800.0f, 600.0f, 0.0f);
    projectionLoc = glGetUniformLocation(guiShader.getShaderProgram(), "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

    gui.loadMenuButtons();

    tempButton.normalTexture.loadTexture("../buton.png");
    tempButton.hoverTexture.loadTexture("../yo.png");
    tempButton.pressedTexture.loadTexture("../yo.png");

    gui.menuButtons.push_back(tempButton);

    tempFunction();

    

    return true;
}

void Program::run() {
    GLfloat deltaTime = 0.0f;
    GLfloat lastFrame = glfwGetTime();
    while (!window.shouldClose()) {
        window.pollEvents();
        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        processInput(deltaTime);
        update(deltaTime);
        render();
        window.swapBuffers();
    }
}

void Program::processInput(GLfloat deltaTime) {
    if (keys[GLFW_KEY_ESCAPE]) {
        glfwSetWindowShouldClose(window.getHandle(), true);
    }
    if (state == MENU) {
        if (isKeyPressedOnce(GLFW_KEY_ENTER)) {
            state = RUNNING;
            std::unique_ptr<Object> obj = std::unique_ptr<Object>(new Object(0.0f));
            obj->setMomentOfInertia(0.0f);
            std::unique_ptr<Collider> collider = std::unique_ptr<Collider>(new PolygonCollider());
            std::vector<glm::vec2> vertices = {
                glm::vec2(-5.0f, 0.1f),
                glm::vec2(5.0f, 0.1f),
                glm::vec2(5.0f, -0.1f),
                glm::vec2(-5.0f, -0.1f)
            };
            collider->setVertices(vertices);
            obj->setCollider(std::move(collider));
            obj->texture.loadTexture("../crate_0.png");
            objects.push_back(std::move(obj));
            objects.back()->setPosition(0.0f, -1.5f);
        }
        if (mousePosition.x >= gui.menuButtons[0].position.x && mousePosition.x < gui.menuButtons[0].position.x + gui.menuButtons[0].size.x &&
            mousePosition.y >= gui.menuButtons[0].position.y && mousePosition.y < gui.menuButtons[0].position.y + gui.menuButtons[0].size.y) {
            if (isMouseButtonPressedOnce(GLFW_MOUSE_BUTTON_LEFT)) std::cout << "yohooo" << std::endl;
        }
    } else if (state == RUNNING) {
        if (isKeyPressedOnce(GLFW_KEY_ENTER)) {
            state = MENU;
            objects.clear();
        }
        if (isKeyPressedOnce(GLFW_KEY_SPACE)) {
            tempFunction();
            objects.back()->setVelocity(0.0f, -0.5f);
        }
        if (isKeyPressedOnce(GLFW_KEY_BACKSPACE)) {
            if (!objects.empty()) {
                objects.pop_back();
            }
        }
        if (isKeyPressedOnce(GLFW_KEY_R)) {
            objects.clear();
        }
    }
}

void Program::update(GLfloat deltaTime) {
    if (state == RUNNING) {
        physics.update(objects, deltaTime);
    }
}

void Program::render() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
    if (state == RUNNING) {
        renderer.render(&simShader, objects);
    } else if (state == MENU) {
        guiRenderer.render(&guiShader, gui.menuButtons);
    }
}

void Program::tempFunction() {
    std::unique_ptr<Object> obj = std::unique_ptr<Object>(new Object(10.0f));
    std::unique_ptr<Collider> collider = std::unique_ptr<Collider>(new PolygonCollider());
    std::vector<glm::vec2> vertices = {
        glm::vec2(-0.25f, -0.25f),
        glm::vec2(0.25f, -0.25f),
        glm::vec2(0.25f, 0.25f),
        glm::vec2(-0.25f, 0.25f)
    };
    collider->setVertices(vertices);
    obj->setCollider(std::move(collider));
    obj->texture.loadTexture("../crate_0.png");
    objects.push_back(std::move(obj));
}

void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    Program* program = static_cast<Program*>(glfwGetWindowUserPointer(window));
    if (program && key >= 0 && key < 1024) {
         if (action == GLFW_PRESS) {
            program->keys[key] = true;
        } else if (action == GLFW_RELEASE) {
            program->keys[key] = false;
        }
    }
}

void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    Program* program = static_cast<Program*>(glfwGetWindowUserPointer(window));
    if (program) {
        program->mousePosition = glm::vec2(xpos, ypos);
    }
}

bool isKeyPressedOnce(int key) {
    static std::vector<bool> previousKeys(1024, false);
    bool isPressed = glfwGetKey(glfwGetCurrentContext(), key) == GLFW_PRESS;
    bool wasPressed = previousKeys[key];
    previousKeys[key] = isPressed;
    return isPressed && !wasPressed;
}

bool isMouseButtonPressedOnce(int button) {
    static std::vector<bool> previousButtons(8, false);
    bool isPressed = glfwGetMouseButton(glfwGetCurrentContext(), button) == GLFW_PRESS;
    bool wasPressed = previousButtons[button];
    previousButtons[button] = isPressed;
    return isPressed && !wasPressed;
}
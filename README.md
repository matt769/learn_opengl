# Intro to OpenGL

I wanted to make a project with some 3D visualisation. I've never used OpenGL before (or any low level 3D graphics API) so first I went through some tutorials (https://learnopengl.com) and did a little playing around.

The information in this readme is predominantly a reference for future me.

There is no significant attempt at any particular standards.

# Build
Build as a standard cmake project. The only system dependency is OpenGL (3.3+).  
```shell
mkdir build
cmake -B build .
cmake --build build
```

# OpenGL context
An OpenGL context is a big piece of state, representing things like
 - what is the currently 'set' buffer that calls to buffer related functions will interact with
 - which shader is active e.g. will be used by any drawing related functions

Overall it seems pretty ugly and a bit awkward to interact with but a lot of this stuff can be wrapped up and abstracted into conceptually simpler entities.  
E.g. base OpenGL
```c++
constexpr float vertices[] = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f};
unsigned int vao_id;
glGenVertexArrays(1, &vao_id);  // create a single Vertex Buffer Object
// bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
//  binding the VAO will capture the subsequent VBO related steps
glBindVertexArray(vao_id);

unsigned int vbo_id;
glGenBuffers(1, &vbo_id);  // create a single buffer
glBindBuffer(GL_ARRAY_BUFFER, vbo_id); // set active buffer
glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // operate on the active buffer
glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), static_cast<void*>(nullptr)); // operate on the active buffer
glEnableVertexAttribArray(0);

... in drawing loop ...
   glBindVertexArray(vao_id);
   glDrawArrays(GL_TRIANGLES, 0, 3);
```
With some basic classes it could look a bit more like  
```c++
Cube cube; // some class we have defined that does all the buffer setup work
cube.draw() // and then a function that enables the relevant buffers and calls the required draw function (+ some extra stuff)
```

## Common workflow
 - Request OpenGL to create an object of specified type (receive id for that object)
 - Attach an object (referred to by id) to an internal openGL ‘mounting point’ referred to by type
 - Further instructions will be done to that mounted/bound object



# How OpenGL, GLAD and GLFW fit together
 
OpenGL is primarily a specification - library doesn't actually provide the implementation of all the functions it specifies. This is done by the actual graphics driver. OpenGL does provide a function to look these up at runtime e.g. `glXGetProcAddress(function_name)` on Linux.        
So if we want to use the OpenGL function `glBindVertexArray`, we can look it up like this...
```c++
// Define type for this function pointer
typedef void (*BindVertexArrayFunctionPtrType)(unsigned int);
...
#//Store the function pointer to the actual implementation
BindVertexArrayFunctionPtrType glBindVertexArray = (BindVertexArrayFunctionPtrType)glXGetProcAddress("glBindVertexArray");
...
// Use it
unsigned int vao = 0;
glBindVertexArray(vao);
```

GLAD does this for us for the whole OpenGL interface, avoiding a lot of boiler plate / repetition. All we need to do is to give it the `glXGetProcAddress` function to use.
```c++
// Once an openGL context is created
gladLoadGL(glXGetProcAddress);
// Now all the function pointers defined in GLAD for all the OpenGL functions will hold the address of the implemented function (from the graphics driver). 
```

GLFW provides an OpenGL context and lots of commonly needed functionality such as creating windows, handling input and events, in a platform agnostic way.  
E.g. when we initialise GLAD, we actually pass the GLFW function `glfwGetProcAddress` which will make sure that the correct loader function is passed through depending on the current platform e.g. `glXGetProcAddress` for Linux. 
```c++
gladLoadGL(glfwGetProcAddress);
```

# LearnOpenGL tutorial notes

Seems like these expect you to be using the headers from glad1.  
I used glad2 which required some minimal differences that are covered by the official glfw example.  
 - glag/glad.h -> glad/gl.h
 - plus some macros (see glfw getting started)

I haven't tried any other OpenGL tutorials but these seemed pretty good. I did not cover some of the more advanced sections since I think I know enough to proceed with the project I wanted this for, and I can learn more stuff if needed as I go. I'd particularly like go through some of the more advanced shader topics.  

The tutorials used GLM library for matrices but I'm familar with Eigen so I used that.  
 - note that OpenGL expects matrices in column major layout which is the Eigen default
 - I did use GLM for convenience for generating projection matrices 

# General experience / mistakes / notes

The OpenGL API does feel rather clunky/outdated, but it does have room for a lot of flexibility and overall I only barely touched its functionalities.  
It seems very unclear to me to understand how to use openGL from the official documentation, so the LearnOpenGL tutorial was fairly critical!  

I had some issues initially displaying things because I completely missed enabling depth testing.  

While experimenting, I tried to draw some OpenGL primitives just using the vertex buffer. But this did not work (there was in fact a note in the triangle tutorial section that for 'core' OpeGL you have to use the vertex array object).  

In general, we don’t have any direct control, access or visibility of the data that opengl is managing (since I guess it is potentially done on the GPU). We just have some ids and we use these ids to refer to the data that opengl manages.  

Most of the time spent in the tutorial exercises and the simple shape viewer program at the end was thinking about  
 - how to handle the input (e.g. current state and callbacks)
 - manage objects (e.g. some drawable entity) and shaders
 - how to interact and manipulate objects

It would be convenient if CLion (IDE) could ‘see’ the definitions of the openGL functions, but presumably due to the indirection / run-time loading by GLAD, that’s not possible? I didn't really look into this so far.  

## Frames and spaces

![https://learnopengl.com](docs/readme/opengl_frame.png)  
I was quite confused for a while until I referred back to the image above, noting that -Z is into the screen (away from the viewer) which means once the scene is transformed into the camera frame, the camera is essentially aligned with the screen as per the frame pictured above, meaning that anything +Z is behind the camera / in the space between the viewer i.e. not ‘within’ the monitor i.e. not visible. Instead we’re looking down the cameras -Z, so anything with -Z when described in the camera frame is visible (assuming within the field of view etc). The camera ‘sees’ along -Z.

While the various transforms from between object/world/camera space are quite familiar to me, clip space, NDC, screen space etc and the transformations to them are less so. I will probably need to review this again soon to give me a chance to remember it properly.   

Clip space (a 3D projective space, if you ignore the clipping part) is the result after the projection matrix is applied.  
Perspective division i.e. divide by x,y,z by w converts 4D homogenous coordinates in clip space to 3D coordinates in NDC.  

I think that the values of the projection matrix are chosen in order to result in a w value that will produce the desired result when perspective division is finally applied? Need to think about this more.  

Then the viewport transform is applied (defined by `glViewport`), converting NDC to window coordinates (I think rather than global screen coordinates which presumably happens somewhere later).

Perspective division done in GPU after vertex shader and before rasterisation, outside of the user's control (aside from the initial setting of the value of w).

At some point I wondered why things didn’t get distorted (in terms of x/y ratio) from being mapped to the NDC - seems that they do, but then they are 'undistorted' when mapped back to screen coordinates (that the initial projection takes viewport aspect ratio, and so does viewport for undistortion).

## Lighting and colours

Didn’t expect how colours/lights are handled but I think it makes sense.  We have white light RGB 1,1,1 (values from 0 to 1 - I guess there’s not concept of light strength or brightness here, just colour) which reflects off a blue object RGB 0,0,1 and so the perceived colour of the object is [1,1,1] element-wise * [0,0,1] = [0,0,1] = blue - which seems sort of obvious but then if you use different light sources e.g. with less blue, then becomes clearer why this is helpful.    
More info: https://learnopengl.com/Lighting/Colors  


## Shaders
I don't like this business of compiling shaders at runtime!  

What outputs of the vertex shader get interpolated? Seems like all user defined outputs are interpolated although there is some option to modify this behaviour.  
Certain attributes will not be interpolated e.g. gl_Position available in fragment shader with same value as set in vertex shader.

Geometry shaders look very cool but I didn't experiment with them yet.    
And interesting to think about options for (non-graphical) parallel computations using shaders.

# Shape view program notes and considerations for future

 - Managing collections of objects as single OpenGL buffer or separate?
 - Maybe it would be convenient to always keep an object+shader pair together?
 - So many options for handling input!
 - I'm leaning towards a single class that wraps up the whole program given all the 'global-ish' state assocaited with handling input etc.
 - My solution for colouring the coordinate frame object seems hacky. I feel like there should be a nicer but still simple way.

![demo](docs/readme/demo.png)

## Bugs
 - internal rotation axis shifting
 - 'unintuitive' orientation behaviour for orbiting objects

# Main resources
https://learnopengl.com - the main tutorial I worked through  
https://glad.dav1d.de/ - to generate the GLAD loader files  
https://registry.khronos.org/OpenGL-Refpages/gl4/ - OpenGL reference  
https://docs.gl/sl4/ - GLSL reference  
https://www.glfw.org/docs/3.3/modules.html - GLFW documentation  

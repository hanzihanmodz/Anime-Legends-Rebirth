#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspgum.h>
#include <pspctrl.h>
#include <math.h>

PSP_MODULE_INFO("Anime Legends Rebirth", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BUFFER_WIDTH 512

static unsigned int __attribute__((aligned(16))) displayList[262144];

typedef struct {
    unsigned int color;
    float x, y, z;
} Vertex;

static const float cube[36][3] = {
    {-0.5f,-0.5f, 0.5f},{0.5f,-0.5f, 0.5f},{0.5f,0.5f,0.5f},
    {-0.5f,-0.5f, 0.5f},{0.5f,0.5f,0.5f},{-0.5f,0.5f,0.5f},
    {0.5f,-0.5f,-0.5f},{-0.5f,-0.5f,-0.5f},{-0.5f,0.5f,-0.5f},
    {0.5f,-0.5f,-0.5f},{-0.5f,0.5f,-0.5f},{0.5f,0.5f,-0.5f},
    {-0.5f,-0.5f,-0.5f},{-0.5f,-0.5f,0.5f},{-0.5f,0.5f,0.5f},
    {-0.5f,-0.5f,-0.5f},{-0.5f,0.5f,0.5f},{-0.5f,0.5f,-0.5f},
    {0.5f,-0.5f,0.5f},{0.5f,-0.5f,-0.5f},{0.5f,0.5f,-0.5f},
    {0.5f,-0.5f,0.5f},{0.5f,0.5f,-0.5f},{0.5f,0.5f,0.5f},
    {-0.5f,0.5f,0.5f},{0.5f,0.5f,0.5f},{0.5f,0.5f,-0.5f},
    {-0.5f,0.5f,0.5f},{0.5f,0.5f,-0.5f},{-0.5f,0.5f,-0.5f},
    {-0.5f,-0.5f,-0.5f},{0.5f,-0.5f,-0.5f},{0.5f,-0.5f,0.5f},
    {-0.5f,-0.5f,-0.5f},{0.5f,-0.5f,0.5f},{-0.5f,-0.5f,0.5f}
};

static void drawBox(float x, float y, float z,
                    float sx, float sy, float sz, unsigned int color)
{
    Vertex *vertices = (Vertex *)sceGuGetMemory(sizeof(Vertex) * 36);
    int i;
    ScePspFVector3 position = {x, y, z};

    if (!vertices) return;
    ScePspFVector3 scale = {sx, sy, sz};

    for (i = 0; i < 36; i++) {
        vertices[i].color = color;
        vertices[i].x = cube[i][0];
        vertices[i].y = cube[i][1];
        vertices[i].z = cube[i][2];
    }

    sceGumPushMatrix();
    sceGumTranslate(&position);
    sceGumScale(&scale);
    sceGumDrawArray(GU_TRIANGLES,
        GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_3D,
        36, 0, vertices);
    sceGumPopMatrix();
}


static void drawFighter(float x, float z, int player, int attacking)
{
    unsigned int jacket = player ? 0xFF2020B8 : 0xFFB05A20;
    unsigned int dark = 0xFF20202A;
    unsigned int hair = player ? 0xFF181820 : 0xFF303038;
    unsigned int skin = 0xFFE6B99A;
    unsigned int accent = player ? 0xFF3030FF : 0xFFFFA040;

    float reach = attacking ? 0.95f : 0.48f;

    /* Legs and boots */
    drawBox(x-0.21f,0.25f,z,0.25f,0.55f,0.30f,dark);
    drawBox(x+0.21f,0.25f,z,0.25f,0.55f,0.30f,dark);
    drawBox(x-0.21f,0.035f,z+0.06f,0.32f,0.16f,0.42f,0xFF101018);
    drawBox(x+0.21f,0.035f,z+0.06f,0.32f,0.16f,0.42f,0xFF101018);

    /* Jacket */
    drawBox(x,0.94f,z,0.76f,0.92f,0.42f,dark);
    drawBox(x,0.98f,z+0.225f,0.55f,0.78f,0.045f,jacket);
    drawBox(x,0.98f,z+0.255f,0.055f,0.75f,0.025f,accent);

    /* Shoulders */
    drawBox(x-0.43f,1.23f,z,0.24f,0.30f,0.34f,jacket);
    drawBox(x+0.43f,1.23f,z,0.24f,0.30f,0.34f,jacket);

    /* Arms */
    drawBox(x-0.49f,0.88f,z,0.22f,0.65f,0.27f,jacket);
    drawBox(x+reach,0.92f,z,0.23f,0.65f,0.27f,jacket);
    drawBox(x-0.49f,0.57f,z+0.02f,0.23f,0.22f,0.29f,dark);
    drawBox(x+reach,0.57f,z+0.02f,0.24f,0.22f,0.29f,dark);

    /* Belt */
    drawBox(x,0.49f,z+0.23f,0.62f,0.10f,0.045f,0xFF707080);
    drawBox(x,0.49f,z+0.26f,0.12f,0.12f,0.035f,accent);

    /* Face */
    drawBox(x,1.62f,z+0.015f,0.48f,0.48f,0.43f,skin);

    /* Anime hair */
    drawBox(x,1.88f,z,0.56f,0.20f,0.49f,hair);
    drawBox(x-0.23f,1.78f,z,0.15f,0.27f,0.40f,hair);
    drawBox(x+0.23f,1.78f,z,0.15f,0.27f,0.40f,hair);
    drawBox(x-0.17f,2.02f,z,0.18f,0.20f,0.22f,hair);
    drawBox(x+0.02f,2.04f,z,0.18f,0.22f,0.22f,hair);
    drawBox(x+0.19f,1.99f,z,0.17f,0.18f,0.22f,hair);

    /* Red hair accents */
    if (player) {
        drawBox(x+0.10f,2.045f,z+0.12f,0.12f,0.055f,0.055f,accent);
        drawBox(x-0.22f,1.91f,z+0.18f,0.07f,0.12f,0.045f,accent);
    }

    /* Eyes */
    drawBox(x-0.11f,1.64f,z+0.235f,0.075f,0.045f,0.025f,0xFF202030);
    drawBox(x+0.11f,1.64f,z+0.235f,0.075f,0.045f,0.025f,0xFF202030);
    drawBox(x,1.53f,z+0.235f,0.10f,0.025f,0.025f,0xFF805050);
}

static void drawArena(void)
{
    int i;
    drawBox(0.0f, -0.18f, 0.0f, 14.0f, 0.30f, 14.0f, 0xFF292333);
    drawBox(0.0f, -0.01f, 0.0f, 9.0f, 0.04f, 9.0f, 0xFF49334D);
    for (i = -1; i <= 1; i += 2) {
        drawBox((float)i * 5.8f, 1.2f, -4.8f, 0.45f, 2.8f, 0.45f, 0xFF702B91);
        drawBox((float)i * 5.8f, 1.2f, 4.8f, 0.45f, 2.8f, 0.45f, 0xFF702B91);
    }
    drawBox(0.0f, 2.7f, -4.8f, 12.0f, 0.18f, 0.35f, 0xFF25203B);
}

int main(void)
{
    SceCtrlData pad;
    float playerX = -1.8f;
    float playerZ = 1.0f;
    int attacking;

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    sceGuInit();
    sceGuStart(GU_DIRECT, displayList);
    sceGuDrawBuffer(GU_PSM_8888, (void *)0, BUFFER_WIDTH);
    sceGuDispBuffer(SCREEN_WIDTH, SCREEN_HEIGHT, (void *)0x88000, BUFFER_WIDTH);
    sceGuDepthBuffer((void *)0x110000, BUFFER_WIDTH);
    sceGuOffset(2048 - SCREEN_WIDTH / 2, 2048 - SCREEN_HEIGHT / 2);
    sceGuViewport(2048, 2048, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuDepthRange(65535, 0);
    sceGuScissor(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuEnable(GU_DEPTH_TEST);
    sceGuDepthFunc(GU_GEQUAL);
    sceGuDisable(GU_CULL_FACE);
    sceGuDisable(GU_TEXTURE_2D);
    sceGuClearColor(0xFF180A20);
    sceGuClearDepth(0);
    sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);

    sceGumMatrixMode(GU_PROJECTION);
    sceGumLoadIdentity();
    sceGumPerspective(48.0f, 16.0f / 9.0f, 0.5f, 100.0f);
    sceGumMatrixMode(GU_VIEW);
    sceGumLoadIdentity();
    {
        ScePspFVector3 eye = {0.0f, 4.2f, 10.5f};
        ScePspFVector3 center = {0.0f, 0.8f, 0.0f};
        ScePspFVector3 up = {0.0f, 1.0f, 0.0f};
        sceGumLookAt(&eye, &center, &up);
    }

    while (1) {
        sceCtrlReadBufferPositive(&pad, 1);
        playerX += ((float)pad.Lx - 128.0f) / 128.0f * 0.075f;
        playerZ -= ((float)pad.Ly - 128.0f) / 128.0f * 0.075f;
        if (playerX < -4.0f) playerX = -4.0f;
        if (playerX > 4.0f) playerX = 4.0f;
        if (playerZ < -3.5f) playerZ = -3.5f;
        if (playerZ > 3.5f) playerZ = 3.5f;
        attacking = (pad.Buttons & PSP_CTRL_CROSS) ? 1 : 0;

        sceGuStart(GU_DIRECT, displayList);
        sceGuClearColor(0xFF180A20);
        sceGuClearDepth(0);
        sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);
        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();
        drawArena();
        drawFighter(playerX, playerZ, 1, attacking);
        drawFighter(1.8f, -1.8f, 0, 0);
        sceGuFinish();
        sceGuSync(0, 0);
        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }
    sceGuTerm();
    sceKernelExitGame();
    return 0;
}

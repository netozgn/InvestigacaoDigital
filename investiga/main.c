#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h> // Para usar strings

#ifdef WIN32
#include <windows.h> // Apenas para Windows
#endif

#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#include <GLUT/glut.h>
#else
#include <GL/gl.h>   // Funções da OpenGL
#include <GL/glu.h>  // Funções da GLU
#include <GL/glut.h> // Funções da FreeGLUT
#endif

// SOIL é a biblioteca para leitura das imagens
#include "SOIL.h"
// Um pixel Pixel (24 bits)
typedef struct
{
    unsigned char r, g, b;
} Pixel;

// Uma imagem Pixel
typedef struct
{
    int width, height;
    Pixel *img;
} Img;

// Protótipos
void load(char *name, Img *pic);
void processa();

// Funções da interface gráfica e OpenGL
void init();
void draw();
void keyboard(unsigned char key, int x, int y);

// Largura e altura da janela
int width, height;

// Fator de multiplicação do ruído
int fator;

// Identificadores de textura
GLuint tex[2];

// As 2 imagens
Img pic[2];

// Imagem selecionada (0,1)
int sel;

// Carrega uma imagem para a struct Img
void load(char *name, Img *pic)
{
    int chan;
    pic->img = (Pixel *)SOIL_load_image(name, &pic->width, &pic->height, &chan, SOIL_LOAD_RGB);
    if (!pic->img)
    {
        printf("SOIL loading error: '%s'\n", SOIL_last_result());
        exit(1);
    }
    printf("Load: %d x %d x %d\n", pic->width, pic->height, chan);
}

int main(int argc, char **argv)
{
    if (argc < 1)
    {
        printf("seeing [im. entrada]\n");
        exit(1);
    }
    glutInit(&argc, argv);

    // Define do modo de operacao da GLUT
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    // pic[0] -> imagem de entrada
    // pic[1] -> imagem de saida

    // Carrega a imagem
    load(argv[1], &pic[0]);

    fator = 5;
    if (argc == 3)
        fator = atoi(argv[2]);

    width = pic[0].width;
    height = pic[0].height;

    // A largura e altura da imagem de saída são iguais às da imagem de entrada (0)
    pic[1].width = pic[0].width;
    pic[1].height = pic[0].height;
    pic[1].img = calloc(pic[1].width * pic[1].height, 3); // W x H x 3 bytes (Pixel)

    // Especifica o tamanho inicial em pixels da janela GLUT
    glutInitWindowSize(width, height);

    // Cria a janela passando como argumento o titulo da mesma
    glutCreateWindow("Analise Forense de Imagens");

    // Registra a funcao callback de redesenho da janela de visualizacao
    glutDisplayFunc(draw);

    // Registra a funcao callback para tratamento das teclas ASCII
    glutKeyboardFunc(keyboard);

    // Exibe as dimensões na tela, para conferência
    printf("Entrada  : %s %d x %d\n", argv[1], pic[0].width, pic[0].height);
    sel = 0; // entrada

    // Define a janela de visualizacao 2D
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0.0, width, height, 0.0);
    glMatrixMode(GL_MODELVIEW);

    // Cria texturas em memória a partir dos pixels das imagens
    tex[0] = SOIL_create_OGL_texture((unsigned char *)pic[0].img, width, height, SOIL_LOAD_RGB, SOIL_CREATE_NEW_ID, 0);
    tex[1] = SOIL_create_OGL_texture((unsigned char *)pic[1].img, width, height, SOIL_LOAD_RGB, SOIL_CREATE_NEW_ID, 0);

    // Aplica o algoritmo
    processa();

    // Entra no loop de eventos, não retorna
    glutMainLoop();
}

int ordena(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

// Aplica o algoritmo e gera a saída em pic[1]
void processa()
{
    int lum = 0;
    // int lum1, lum2, lum3, lum4, lum5, lum6, lum7, lum8, lum9;
    // int medianaLum[9] = {lum1, lum2, lum3, lum4, lum5, lum6, lum7, lum8, lum9};
    // int mediana = 0;
    //  Converte para interpretar como matriz
    Pixel(*in)[width] = (Pixel(*)[width])pic[0].img;
    Pixel(*out)[width] = (Pixel(*)[width])pic[1].img;
    // PASSA TODA IMAGEM PRA CINZA ANTES
    // Aplica o algoritmo e gera a saida em out (pic[1].img)
    // ...
    // ...
    int regsize = 3;
    int tam = regsize * regsize;

    printf("Region size*size: %d\n", tam);
    printf("Fator: %d\n\n", fator);
    // Passando a imagem pra cinza:
    int aux[height][width];
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            lum = (in[y][x].g * 0.59) + (in[y][x].r * 0.30) + (in[y][x].b * 0.11);
            aux[y][x] = lum;
        }
    }

    for (int y = 1; y < height - 1; y++)
    {
        for (int x = 1; x < width - 1; x++)
        {
            int medianaLum[9] = {
                aux[y + 1][x - 1],
                aux[y + 1][x],
                aux[y + 1][x + 1],
                aux[y][x - 1],
                aux[y][x],
                aux[y][x + 1],
                aux[y - 1][x - 1],
                aux[y - 1][x],
                aux[y - 1][x + 1]};

            // Vetor auxiliar
            int posicoes[9][2] = {// 9 PIXELS CADA UM COM y E x
                                  {y + 1, x - 1},
                                  {y + 1, x},
                                  {y + 1, x + 1},
                                  {y, x - 1},
                                  {y, x},
                                  {y, x + 1},
                                  {y - 1, x - 1},
                                  {y - 1, x},
                                  {y - 1, x + 1}};

            // calculando a mediana
            for (int i = 0; i < 9 - 1; i++)
            {
                for (int j = i + 1; j < 9; j++)
                {
                    if (medianaLum[i] > medianaLum[j])
                    {
                        int tempLum = medianaLum[i];
                        medianaLum[i] = medianaLum[j];
                        medianaLum[j] = tempLum;

                        // mediana ficou na posição da metade do array

                        int tempPos[2] = {posicoes[i][0], posicoes[i][1]}; // cria uma temporaria com y e x do i.
                        posicoes[i][0] = posicoes[j][0];                   // y de i recebe y do j
                        posicoes[i][1] = posicoes[j][1];                   // x do i recebe x do j
                        posicoes[j][0] = tempPos[0];                       // y do j recehe y do i
                        posicoes[j][1] = tempPos[1];                       // x do j recebe o x do i
                    }
                }
            }

            int medianaY = posicoes[4][0]; // y do pixel na pos 4
            int medianaX = posicoes[4][1]; // x do pixel na pos 4
            Pixel pixelDaMediana = in[medianaY][medianaX];

            out[y][x].r = fmax(0, fmin(255, (in[y][x].r - pixelDaMediana.r) * fator));
            out[y][x].g = fmax(0, fmin(255, (in[y][x].g - pixelDaMediana.g) * fator));
            out[y][x].b = fmax(0, fmin(255, (in[y][x].b - pixelDaMediana.b) * fator));
        }
    }
    // Se desejar salvar a imagem de saída, descomente a linha abaixo
    // SOIL_save_image("out.bmp", SOIL_SAVE_TYPE_BMP, pic[1].width, pic[1].height, 3, (const unsigned char *)pic[1].img);

    // Faz upload da nova textura na GPU - NÃO ALTERAR
    glBindTexture(GL_TEXTURE_2D, tex[1]);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, out);
}

// Gerencia eventos de teclado
void keyboard(unsigned char key, int x, int y)
{
    if (key == 27)
    {
        // ESC: libera memória e finaliza
        free(pic[0].img);
        free(pic[1].img);
        exit(1);
    }
    if (key >= '1' && key <= '2')
        // 1-2: seleciona a imagem correspondente (origem ou destino)
        sel = key - '1';

    if (key == '=')
    {
        fator += 5;
        processa();
    }
    if (key == '-')
    {
        fator -= 5;
        processa();
    }
    glutPostRedisplay();
}

// Callback de redesenho da tela
void draw()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Preto
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Para outras cores, veja exemplos em /etc/X11/Pixel.txt

    glColor3ub(255, 255, 255); // branco

    // Ativa a textura corresponde à imagem desejada
    glBindTexture(GL_TEXTURE_2D, tex[sel]);
    // E desenha um retângulo que ocupa toda a tela
    glEnable(GL_TEXTURE_2D);
    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(0, 0);

    glTexCoord2f(1, 0);
    glVertex2f(pic[sel].width, 0);

    glTexCoord2f(1, 1);
    glVertex2f(pic[sel].width, pic[sel].height);

    glTexCoord2f(0, 1);
    glVertex2f(0, pic[sel].height);

    glEnd();
    glDisable(GL_TEXTURE_2D);

    // Exibe a imagem
    glutSwapBuffers();
}

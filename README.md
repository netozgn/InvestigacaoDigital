# Investigação Digital — Amplificação de Ruído em Imagens

**Autor:** Fernando C. Neto  
**Data:** 7 de outubro de 2024  
**Disciplina:** Programação em Baixo Nível  

---

## 🧠 Visão Geral

Este projeto teve como objetivo realizar **análise forense de imagens digitais**, utilizando **amplificação de ruído** para identificar possíveis **fraudes e adulterações**.

O código foi desenvolvido em **linguagem C**, com base em um esqueleto fornecido pelo professor, e utiliza conceitos avançados de **processamento de imagem**, **cálculo de mediana** e **manipulação de pixels RGB**.

---

## ⚙️ Funcionamento

A aplicação processa uma imagem e gera uma segunda imagem com o ruído amplificado, permitindo observar padrões invisíveis a olho nu.  

As principais etapas do processamento incluem:

1. **Leitura da imagem original**  
   Carregamento da imagem e criação de uma matriz auxiliar para armazenar valores de luminosidade.

2. **Cálculo da luminosidade dos pixels**  
   Utiliza uma fórmula fornecida em aula para obter a intensidade luminosa de cada pixel RGB.

3. **Filtro da mediana (3x3)**  
   Cada pixel é comparado com seus 8 vizinhos, e a mediana das luminosidades é calculada para detectar variações de ruído.

4. **Amplificação do ruído**  
   O valor da mediana é subtraído do pixel original, e o resultado é amplificado por um fator ajustável.

5. **Exibição e comparação**  
   A imagem processada é exibida lado a lado com a original, permitindo comparação visual.

---

## 🧩 Estrutura do Código

- **`main.c`** — Ponto de entrada do programa.  
- **`processa()`** — Função principal alterada, responsável pelo cálculo da mediana e amplificação do ruído.  
- **`Pixel` struct** — Representa cada pixel da imagem, contendo componentes RGB e campo `intensidade`.  
- **Bibliotecas utilizadas:**  
  - [OpenGL](https://www.opengl.org/)  
  - [SOIL (Simple OpenGL Image Library)](http://www.lonesock.net/soil.html)

---

## 🚀 Execução

1. Compile o código:
   ```bash
   gcc main.c -lGL -lGLU -lglut -lSOIL -o investigacao

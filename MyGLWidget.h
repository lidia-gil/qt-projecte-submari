#define GLM_FORCE_RADIANS
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLWidget>
#include <QOpenGLShader>
#include <QOpenGLShaderProgram>
#include <QKeyEvent>
#include <QMouseEvent>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "model.h"
#include "A3GLWidget.h"


//includes adicionals

#include <QColorDialog> // ¡Importante! Incluir el header
#include <QColor>
#include <QObject>      // Para QObject y la función sender()
#include <QCheckBox> // Si no lo tienes ya, para QRadioButton
#include <QPalette>     // Si estás usando QPalette

class MyGLWidget : public A3GLWidget
{
  Q_OBJECT

  public:
    MyGLWidget (QWidget *parent=0);
    ~MyGLWidget ();

  protected:

    void iniEscena () override;
    void carregaUniformLocations () override;
    virtual void keyPressEvent (QKeyEvent *event);
    void paintGL() override;

  // variables

    glm::vec3 llumAmbient = glm::vec3(0.1, 0.1, 0.1);
    glm::vec3 colFocus = glm::vec3(0.1, 0.6, 0.5);
    glm::vec3 posicioFocus = glm::vec3(0, 50, 0);
    glm::vec3 posAntena = glm::vec3(0.0, 2.44, 1.37);

    glm::vec3 colFocusSubmari[NUM_FOCUS];
    glm::vec4 posFocusSCO[NUM_FOCUS];
    float focusApagat[NUM_FOCUS];

    float pintaSubmari2Cop = false;
    float pintaPrisma = false;

    int numFocus; // indica el número del focus seleccionat a l'interfície


  // Uniform located

    GLuint llumAmbientLoc;
    GLuint posicioFocusLoc;
    GLuint colorFocusLoc;

    GLuint posFocusLoc[NUM_FOCUS];
    GLuint colFocusLoc[NUM_FOCUS];
    GLuint focusApagatLoc[NUM_FOCUS];

    GLuint posAntenaLoc;
    GLuint pintaSubmari2CopLoc;
    GLuint pintaPrismaLoc;


  private:

    signals:

    public slots:

      void canviaValorIntensitatFocus(int valor);
      void canviaColorFocusSubmari(bool clicked);

      void engegaFocusSubmari1(bool cliked);
      void engegaFocusSubmari2(bool cliked);
      void engegaFocusSubmari3(bool cliked);
      void engegaFocusSubmari4(bool cliked);
};


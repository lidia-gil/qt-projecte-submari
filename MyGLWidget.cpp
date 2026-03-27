#include "MyGLWidget.h"

#include <iostream>

MyGLWidget::MyGLWidget (QWidget* parent) : A3GLWidget(parent)
{
}

MyGLWidget::~MyGLWidget()
{
}


void MyGLWidget::iniEscena ()
{
    creaBuffersModels();
    creaBuffersQuadrat(glm::vec3(1.0,1.0,1.0),
                       &VAO_Cub_Debug, 0.5f);
    //--------------------------------------------------
    centreEsc = glm::vec3 (0, 2, 0);
    radiEsc = 10;
    //--------------------------------------------------
    SubmarinePos = glm::vec3(1.0, 4.0, 2.0);
    glUniform3fv (posicioFocusLoc, 1, &posicioFocus[0]);
    glUniform3fv (colorFocusLoc, 1, &colFocus[0]);
    glUniform3fv (llumAmbientLoc, 1, &llumAmbient[0]);

    // estats incials dels 4 focus

    posFocus[0] = glm::vec3(0.44, 0.85, 3.47);
    posFocus[1] = glm::vec3(0.88, 0.85, 2.83);
    posFocus[2] = glm::vec3(-0.95, 0.85, 2.83);
    posFocus[3] = glm::vec3(-0.45, 0.85, 3.47);

    colFocusSubmari[0] = glm::vec3(0,1,0);
    colFocusSubmari[1] = glm::vec3(0,1,0);
    colFocusSubmari[2] = glm::vec3(0,1,0);
    colFocusSubmari[3] = glm::vec3(0,1,0);

    focusApagat[0] = false;
    focusApagat[1] = false;
    focusApagat[2] = false;
    focusApagat[3] = false;
}

void MyGLWidget::paintGL ()
{
// Aquest codi és necessari únicament per a MACs amb pantalla retina.
#ifdef __APPLE__
    GLint vp[4];
    glGetIntegerv (GL_VIEWPORT, vp);
    ample = vp[2];
    alt = vp[3];
#endif

    // En cas de voler canviar els paràmetres del viewport, descomenteu la crida següent i
    // useu els paràmetres que considereu (els que hi ha són els de per defecte)
    //  glViewport (0, 0, ample, alt);

    projectTransform ();
    viewTransform ();
    // Esborrem el frame-buffer i el depth-buffer

    glClearColor(0/255.0f, 44/255.0f, 61/255.0f, 1.f);

    glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    // li pasem la TG actualitzada

    modelTransformSubmarine();

    glm::vec3 posAntenaSCO = View * Submarine_TG * glm::vec4(posAntena, 1.0);

    glUniform4fv(posAntenaLoc, 1, &posAntenaSCO[0]);

    for (int i = 0; i < 4; i++) {

        posFocusSCO[i] = View * Submarine_TG * glm::vec4 (posFocus[i], 1.0);

        glUniform3fv (colFocusLoc[i], 1, &colFocusSubmari[i][0]);
        glUniform4fv (posFocusLoc[i], 1, &posFocusSCO[i][0]);
        glUniform1f (focusApagatLoc[i], focusApagat[i]);
    }

    //--------------------------------------------------------
    // Activem el VAO per a pintar el fons marí

    pintaSubmari2Cop = false;
    glUniform1f (pintaSubmari2CopLoc, pintaSubmari2Cop);
    glBindVertexArray (VAO_models[REEF]);
    modelTransformReef();
    glDrawArrays(GL_TRIANGLES, 0, models[REEF].faces().size()*3);

    //--------------------------------------------------------
    // Activem el VAO per a pintar el Submarí

    glBlendFunc(GL_ONE, GL_ZERO);
    glBindVertexArray (VAO_models[SUBMARINE]);
    modelTransformSubmarine();
    glDrawArrays(GL_TRIANGLES, 0, models[SUBMARINE].faces().size()*3);

    pintaSubmari2Cop = true;
    glUniform1f (pintaSubmari2CopLoc, pintaSubmari2Cop);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBindVertexArray (VAO_models[SUBMARINE]);
    modelTransformSubmarine();
    glDrawArrays(GL_TRIANGLES, 0, models[SUBMARINE].faces().size()*3);

    //--------------------------------------------------------
    // Activem el VAO per a pintar el Submarí

    pintaSubmari2Cop = false;
    glUniform1f (pintaSubmari2CopLoc, pintaSubmari2Cop);
    pintaPrisma = true;
    glUniform1f (pintaPrismaLoc, pintaPrisma);
    glBindVertexArray (VAO_models[SEA]);
    modelTransformSea();
    glDrawArrays(GL_TRIANGLES, 0, models[SEA].faces().size()*3);
    pintaPrisma = false;
    glUniform1f (pintaPrismaLoc, pintaPrisma);

    glBindVertexArray(0);
}


void MyGLWidget::keyPressEvent(QKeyEvent* event)
{
    makeCurrent();

    switch (event->key()) {
        case Qt::Key_A: {

            SubmarinePos.x--;
            break;
        }
        case Qt::Key_D: {

            ++SubmarinePos.x;
            break;
        }
        case Qt::Key_Up: {

            ++SubmarinePos.y;
            break;
        }
        case Qt::Key_Down: {

            SubmarinePos.y--;
            break;
        }
        case Qt::Key_W: {

            SubmarinePos.z--;
            break;
        }
        case Qt::Key_S: {

            ++SubmarinePos.z;
            break;
        }
        default: event->ignore();
    }
    update();
}


void MyGLWidget::canviaValorIntensitatFocus(int valor) {

    makeCurrent();
    float intensitat = valor / 100.0f;
    glm::vec3 auxColFocus = colFocus * intensitat;
    glUniform3fv (colorFocusLoc, 1, &auxColFocus[0]);
    update();
}

void MyGLWidget::engegaFocusSubmari1(bool cliked){

    numFocus = 0;
    canviaColorFocusSubmari(cliked);
}
void MyGLWidget::engegaFocusSubmari2(bool cliked){

    numFocus = 1;
    canviaColorFocusSubmari(cliked);
}
void MyGLWidget::engegaFocusSubmari3(bool cliked){

    numFocus = 2;
    canviaColorFocusSubmari(cliked);
}
void MyGLWidget::engegaFocusSubmari4(bool cliked){

    numFocus = 3;
    canviaColorFocusSubmari(cliked);
}

void MyGLWidget::canviaColorFocusSubmari(bool clicked) {

    QCheckBox* CheckBoxModificada = qobject_cast<QCheckBox*>(sender());

    if (clicked) {

        QColorDialog dialog(this);

        if (dialog.exec() == QDialog::Accepted) {

            focusApagat[numFocus] = false;

            QColor color = dialog.selectedColor(); // aqui em guardo el color seleccionat

            float red = color.redF();
            float green = color.greenF();
            float blue = color.blueF();

            colFocusSubmari[numFocus] = glm::vec3(red,green,blue);

            QString styleSheet =  "QCheckBox {"
                                 "    padding-left: 20px;"
                                 "    spacing: 5px;"
                                 "}"
                                 "QCheckBox::indicator {"
                                 "    width: 15px;"
                                 "    height: 15px;"
                                 "    border: 2px solid gray;"
                                 "    background-color: lightgray;"
                                 "    margin-top: 0px; /* Asegura este también */"
                                 "    margin-bottom: 0px;"
                                 "    margin-left: 0px;"
                                 "    margin-right: 0px;"
                                 "}"

                                 "QCheckBox::indicator:checked {"
                                 "    background-color: %1;"
                                 "}";


            CheckBoxModificada->setStyleSheet(styleSheet.arg(color.name()));
        } else { // li dona a cacelar i no escull color

            CheckBoxModificada->setChecked(false);
            clicked = false;
        }
    }

    if (!clicked ) {

        focusApagat[numFocus] = true;

        QString styleSheet = "QCheckBox {"
                             "    padding-left: 20px;"
                             "    spacing: 5px;"
                             "}"
                             "QCheckBox::indicator {"
                             "    width: 15px;"
                             "    height: 15px;"
                             "    border: 2px solid gray;"
                             "    background-color: lightgray;"
                             "}"
                             "QCheckBox::indicator:checked {"
                             "    border: 2px solid gray;"
                             "    background-color: lightgray;"
                             "}";
        CheckBoxModificada->setStyleSheet(styleSheet);
    }
    update();
}


void MyGLWidget::carregaUniformLocations(){

    // Aquí podeu afegir tot el codi relatiu a
    // la inicialització dels uniforms locators: glGetUniformLocation....
    // sense necessitat de sobreescriure la funció A3GLWidget::carregaShaders()
    // sencera.
    llumAmbientLoc = glGetUniformLocation (program->programId(), "llumAmbient");
    colorFocusLoc = glGetUniformLocation (program->programId(), "colFocus");
    posicioFocusLoc = glGetUniformLocation (program->programId(), "posicioFocus");

    posFocusLoc[0] = glGetUniformLocation (program->programId(), "posFocus[0]");
    posFocusLoc[1] = glGetUniformLocation (program->programId(), "posFocus[1]");
    posFocusLoc[2] = glGetUniformLocation (program->programId(), "posFocus[2]");
    posFocusLoc[3] = glGetUniformLocation (program->programId(), "posFocus[3]");

    colFocusLoc[0] = glGetUniformLocation (program->programId(), "colFocusSubmari[0]");
    colFocusLoc[1] = glGetUniformLocation (program->programId(), "colFocusSubmari[1]");
    colFocusLoc[2] = glGetUniformLocation (program->programId(), "colFocusSubmari[2]");
    colFocusLoc[3] = glGetUniformLocation (program->programId(), "colFocusSubmari[3]");

    posAntenaLoc = glGetUniformLocation (program->programId(), "posAntena");
    pintaSubmari2CopLoc = glGetUniformLocation (program->programId(), "pintaSubmari2Cop");
    pintaPrismaLoc = glGetUniformLocation (program->programId(), "pintaPrisma");

    focusApagatLoc[0] = glGetUniformLocation (program->programId(), "focusApagat[0]");
    focusApagatLoc[1] = glGetUniformLocation (program->programId(), "focusApagat[1]");
    focusApagatLoc[2] = glGetUniformLocation (program->programId(), "focusApagat[2]");
    focusApagatLoc[3] = glGetUniformLocation (program->programId(), "focusApagat[3]");
}

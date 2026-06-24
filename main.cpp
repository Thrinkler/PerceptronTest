#include <iostream>
#include <fstream>
#include <random>
#include "perceptron.h"
#include "cmake-build-debug/FigureCreator.h"
using  namespace std;
float graph(float x, float y) {
    return (x < 0.2f && y < 0.5f) ? 1.0f : 0.0f;
}

const std::string RESET   = "\033[0m";
const std::string RED     = "\033[31m";

void exportData(const perceptron& p) {
    std::ofstream file("output.csv");
    file << "x,y_pred\n";
    for (float x = 0.0f; x <= 1.0f; x += 0.01f) {
        file << (x * 100.0f) << "," << p.predict({x, 0.0f})[0] << "\n";
    }
    file.close();
}

void sayWhatItIs(vector<float> outs, bool isPred) {
    if (isPred) cout << "Creo que es un ";
    else cout << "es un ";
    float biggest = 0;
    int ind = 0;
    for (int i = 0; i < outs.size(); i++) {
        if (outs[i] > biggest) {biggest = outs[i]; ind = i; }
    }
    switch (ind) {
        case 0:
            cout << "cuadrado ";
            break;
            case 1:
            cout << "circulo ";
            break;

            case 2:
            cout << "triangulo ";
            break;
            default:
            cout << "error ";
    }
    if (isPred) { cout << "con un " << biggest*100 << "% de certeza";}

    cout<< endl;
}

void print_figure(int size, vector<float> figure) {
    for (int x = 0; x < size; x++) {
        for (int y = 0; y < size; y++) {
            if (figure[x*size+y] != 0.0f) cout << RED;
            else cout << RESET;
            cout << (figure[x*size+y]) << " ";
        }
        cout << endl;
    }

}

int main() {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<float> distribucion(0.0f, 1.0f);

    int fig_size = 20;

    FigureCreator creator(fig_size);
    perceptron perc = perceptron(fig_size*fig_size,3);


    vector<float> figure = creator.makeFigure();
    print_figure(fig_size,figure);

    for (int i = 0; i < 200000000; i++) {
        figure = creator.makeFigure();
        vector<float> prediction = perc.predict(figure);
        perc.predict(figure, creator.last_figure);
    }

    for (int i = 0; i < 30; i++) {
        figure = creator.makeFigure();
        vector<float> prediction = perc.predict(figure);
        sayWhatItIs(prediction,true);
        sayWhatItIs(creator.last_figure,false);
        cout << endl;
        print_figure(fig_size,figure);
    }

}

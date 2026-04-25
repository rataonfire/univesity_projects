#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

class Matrix
{
private:
    int x = 0;
    int y = 0;
public:
    int getX() { return x; }
    void setX(int x) { this->x = x; }
    int getY() { return y; }
    void setY(int y) { this->y = y; }
};

class Points
{
private:
    static Matrix* bigmatrix;
    static int n;
    static int maxX;
    static int maxY;

    static void setN()
    {
        cout << "Enter number of points:\n";
        cin >> n;
    }
    static Matrix* setAndGetMatrix()
    {
        setN();
        return new Matrix[n];
    }
public:
    static void formPoints()
    {
        bigmatrix = setAndGetMatrix();
        readFromFile();
        outPut();
        determineMaxX();
        determineMaxY();
    }
    static Matrix* getMatrix() { return bigmatrix; }

    static void readFromFile()
    {
        ifstream read("task.txt");
        if (!read.is_open())
        {
            cout << "Error! File not found!\n";
        }
        for (int i = 0; i < n; i++)
        {
            int x1, y1;
            read >> x1;
            bigmatrix[i].setX(x1);
            read >> y1;
            bigmatrix[i].setY(y1);
        }
        read.close();
    }

    static void outPut()
    {
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
        {
            print << "Error! File not found!\n";
        }
        for (int i = 0; i < n; i++)
        {
            print << i + 1 << " point - ";
            print << "(" << bigmatrix[i].getX() << ", ";
            print << bigmatrix[i].getY() << ")\n";
        }
        print.close();
    }

    static Matrix* getBigMatrix() { return bigmatrix; }
    static int getN() { return n; }

    static void determineMaxX()
    {
        maxX = 0;
        for (int i = 0; i < Points::n; i++)
            if (bigmatrix[i].getX() > maxX) maxX = bigmatrix[i].getX();
    }
    static void determineMaxY()
    {
        maxY = 0;
        for (int i = 0; i < Points::n; i++)
            if (bigmatrix[i].getY() > maxY) maxY = bigmatrix[i].getY();
    }
    static int getMaxX() { return maxX; }
    static int getMaxY() { return maxY; }
};

Matrix* Points::bigmatrix;
int Points::n;
int Points::maxX;
int Points::maxY;

class ConnectionChromosome
{
private:
    int** random;
    int** out;
    int indexOut = 0;
    int* tmp1;
    int* tmp2;
    int p2 = 0;
public:
    void formConnectionChromosome(int ord)
    {
        formRandomArray();
        printRandomArray(ord);
        formTmp1();
        formTmp2();
        formOut();
        connectionChromosomeAlgorithm();
        printOut(ord);
    }

    void formConnectionChromosomeForChild(int ord, int** random1, int** random2)
    {
        int randI = rand() % (Points::getN() - 2);
        random = new int*[Points::getN() - 1];
        for (int i = 0; i < Points::getN() - 1; i++)
            random[i] = new int[2];
        for (int i = 0; i < randI; i++)
            for (int j = 0; j < 2; j++)
                random[i][j] = random1[i][j];
        for (int i = randI; i < Points::getN() - 1; i++)
            for (int j = 0; j < 2; j++)
                random[i][j] = random2[i][j];
        printRandomArray(ord);
        formTmp1();
        formTmp2();
        formOut();
        connectionChromosomeAlgorithm();
        printOut(ord);
    }

    void connectionChromosomeAlgorithm()
    {
        int localN = Points::getN();
        for (int i = 0; i < Points::getN() - 1; i++)
            for (int j = 0; j < 2; j++)
            {
                if ((i == 0) || (j == 0))
                {
                    int index = random[i][j] % localN;
                    tmp2[p2] = tmp1[index];
                    out[indexOut][j] = tmp1[index];
                    tmp1[index] = 0;
                    shiftZerosInTmp1();
                    localN--;
                    p2++;
                    if ((i == 0) && (j == 1)) indexOut++;
                }
                else
                {
                    int index = random[i][1] % (p2 - 1);
                    out[indexOut][1] = tmp2[index];
                    indexOut++;
                }
            }
    }

    void formRandomArray()
    {
        random = new int*[Points::getN() - 1];
        for (int i = 0; i < Points::getN() - 1; i++)
            random[i] = new int[2];
        for (int i = 0; i < Points::getN() - 1; i++)
            for (int j = 0; j < 2; j++)
                random[i][j] = rand() % 900 + 100;
    }

    void printRandomArray(int ord)
    {
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
            cout << "Error! File not found!\n";
        print << ord + 1 << " random array:\n";
        for (int i = 0; i < Points::getN() - 1; i++)
            for (int j = 0; j < 2; j++)
            {
                if (j == 0) print << "(" << random[i][j] << ",";
                if (j == 1) print << random[i][j] << ")";
                if ((j == 1) && (i != Points::getN() - 1)) print << " ";
            }
        print << endl;
        print.close();
    }

    void formTmp1()
    {
        tmp1 = new int[Points::getN()];
        for (int i = 0; i < Points::getN(); i++)
            tmp1[i] = i + 1;
    }

    void shiftZerosInTmp1()
    {
        for (int i = 0; i < Points::getN(); i++)
            if (tmp1[i] == 0)
                for (int j = i; j < Points::getN() - 1; j++)
                {
                    int tmp = tmp1[j];
                    tmp1[j] = tmp1[j + 1];
                    tmp1[j + 1] = tmp;
                }
    }

    void formTmp2()
    {
        tmp2 = new int[Points::getN()];
        for (int i = 0; i < Points::getN(); i++)
            tmp2[i] = 0;
    }

    void formOut()
    {
        out = new int*[Points::getN() - 1];
        for (int i = 0; i < Points::getN() - 1; i++)
            out[i] = new int[2];
        for (int i = 0; i < Points::getN() - 1; i++)
            for (int j = 0; j < 2; j++)
                out[i][j] = 0;
    }

    void printOut(int ord)
    {
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
            print << "Error! File not found!\n";
        print << ord + 1 << " Out array:\n";
        for (int i = 0; i < Points::getN() - 1; i++)
            for (int j = 0; j < 2; j++)
            {
                if (j == 0) print << "(" << out[i][j] << ",";
                if (j == 1) print << out[i][j] << ")";
                if ((j == 1) && (i != Points::getN() - 1)) print << " ";
            }
        print << endl;
        print.close();
    }

    void printOutAfter(int ord)
    {
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
            print << "Error! File not found!\n";
        print << ord + 1 << " Out array after transform:\n";
        for (int i = 0; i < Points::getN() - 1; i++)
            for (int j = 0; j < 2; j++)
            {
                if (j == 0) print << "(" << out[i][j] << ",";
                if (j == 1) print << out[i][j] << ")";
                if ((j == 1) && (i != Points::getN() - 1)) print << " ";
            }
        print << endl;
        print.close();
    }

    int** getOut() { return out; }
    void setOut(int** newOut) { out = newOut; }
    int** getRandomArray() { return random; }
};

class OrderChromosome
{
private:
    int* orderArray;
public:
    void formOrderChromosome(int order)
    {
        orderArray = new int[Points::getN() - 1];
        int* tmpArray = new int[Points::getN() - 1];
        bool noThatNumber = false;
        int tmpNumber = 0;
        int tmpPointer = 0;

        for (int i = 0; i < Points::getN() - 1; i++)
        {
            orderArray[i] = 0;
            tmpArray[i] = 0;
        }
        for (int i = 0; i < Points::getN() - 1; i++)
        {
            while (noThatNumber == false)
            {
                noThatNumber = true;
                tmpNumber = 1 + rand() % (Points::getN() - 1);
                for (int j = 0; j < tmpPointer; j++)
                    if (tmpNumber == tmpArray[j]) noThatNumber = false;
            }
            noThatNumber = false;
            orderArray[i] = tmpNumber;
            tmpArray[tmpPointer] = tmpNumber;
            tmpPointer++;
        }
        printOrderChromosome(order);
        delete[] tmpArray;
    }

    void printOrderChromosome(int order)
    {
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
            print << "Error! File not found!\n";
        print << order + 1 << " order array: ";
        for (int i = 0; i < Points::getN() - 1; i++)
            print << orderArray[i] << " ";
        print << endl;
        print.close();
    }

    int* getOrderArray() { return orderArray; }

    int** sortOutWithOrderArray(int** out)
    {
        int** testOutArray = new int*[Points::getN() - 1];
        for (int i = 0; i < Points::getN() - 1; i++)
            testOutArray[i] = new int[2];
        for (int i = 0; i < Points::getN() - 1; i++)
            for (int j = 0; j < 2; j++)
                testOutArray[i][j] = out[i][j];
        for (int i = 0; i < Points::getN() - 1; i++)
        {
            int indexOrder = orderArray[i];
            out[i] = testOutArray[indexOrder - 1];
        }
        return out;
    }
};

class VariantChromosome
{
private:
    int* variantArray;
public:
    void formVariantChromosome(int order)
    {
        variantArray = new int[Points::getN() - 1];
        for (int i = 0; i < Points::getN() - 1; i++)
            variantArray[i] = rand() % 2;
        printVariantChromosome(order);
    }

    void printVariantChromosome(int order)
    {
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
            cout << "Error! File not found!\n";
        print << order + 1 << " variant array: ";
        for (int i = 0; i < Points::getN() - 1; i++)
            print << variantArray[i] << " ";
        print << endl;
        print.close();
    }

    int* getVariantArray() { return variantArray; }

    void changeArrayForMutant()
    {
        int r = rand() % (Points::getN() - 2);
        variantArray[r] = (variantArray[r] == 0) ? 1 : 0;
    }
};

class Species
{
private:
    ConnectionChromosome connectionChromosome;
    OrderChromosome orderChromosome;
    VariantChromosome variantChromosome;
    int** treeMatrix;
public:
    void setConnectionChromosome(int order)
    {
        connectionChromosome.formConnectionChromosome(order);
    }
    void setConnectionChromosomeForChild(int order, int** rand1, int** rand2)
    {
        connectionChromosome.formConnectionChromosomeForChild(order, rand1, rand2);
    }
    void setVariantChromosome(int order)
    {
        variantChromosome.formVariantChromosome(order);
    }
    void setOrderChromosome(int order)
    {
        orderChromosome.formOrderChromosome(order);
    }
    void setTreeMatrix(int order)
    {
        treeMatrix = new int*[Points::getMaxY() + 1];
        for (int i = 0; i < Points::getMaxY() + 1; i++)
            treeMatrix[i] = new int[Points::getMaxX() + 1];
        for (int i = 0; i < Points::getMaxY() + 1; i++)
            for (int j = 0; j < Points::getMaxX() + 1; j++)
                treeMatrix[i][j] = 0;
    }

    void printTreeMatrix(int order)
    {
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
            cout << "Error! File not found!\n";
        print << order + 1 << " Tree:\n";
        for (int i = 0; i < Points::getMaxY() + 1; i++)
            for (int j = 0; j < Points::getMaxX() + 1; j++)
            {
                print << treeMatrix[i][j] << " ";
                if (j == Points::getMaxX()) print << endl;
            }
        print << endl;
        print.close();
    }

    void sortOutWithOrderArray(int order)
    {
        int** out = connectionChromosome.getOut();
        connectionChromosome.setOut(orderChromosome.sortOutWithOrderArray(out));
        connectionChromosome.printOutAfter(order);
    }

    void treeBuilding(int order)
    {
        int** vertexArray = connectionChromosome.getOut();
        int* vArray = variantChromosome.getVariantArray();
        Matrix* points = Points::getBigMatrix();

        for (int i = 0; i < Points::getN() - 1; i++)
        {
            int firstPointNumber = vertexArray[i][0];
            int secondPointNumber = vertexArray[i][1];
            Matrix firstPoint = points[firstPointNumber - 1];
            Matrix secondPoint = points[secondPointNumber - 1];
            int realSecondPointY = Points::getMaxY() - secondPoint.getY();

            if (vArray[i] == 0)
            {
                bool completed = false;
                int currentX = firstPoint.getX();
                int currentY = Points::getMaxY() - firstPoint.getY();
                if (currentX < secondPoint.getX())
                    while (!completed) { treeMatrix[currentY][currentX] = 1; if (currentX == secondPoint.getX()) completed = true; else currentX++; }
                else if (currentX > secondPoint.getX())
                    while (!completed) { treeMatrix[currentY][currentX] = 1; if (currentX == secondPoint.getX()) completed = true; else currentX--; }
                completed = false;
                if (currentY < realSecondPointY)
                    while (!completed) { treeMatrix[currentY][currentX] = 1; if (currentY == realSecondPointY) completed = true; else currentY++; }
                else if (currentY > realSecondPointY)
                    while (!completed) { treeMatrix[currentY][currentX] = 1; if (currentY == realSecondPointY) completed = true; else currentY--; }
            }
            else if (vArray[i] == 1)
            {
                bool completed = false;
                int currentX = firstPoint.getX();
                int currentY = Points::getMaxY() - firstPoint.getY();
                if (currentY < realSecondPointY)
                    while (!completed) { treeMatrix[currentY][currentX] = 1; if (currentY == realSecondPointY) completed = true; else currentY++; }
                else if (currentY > realSecondPointY)
                    while (!completed) { treeMatrix[currentY][currentX] = 1; if (currentY == realSecondPointY) completed = true; else currentY--; }
                completed = false;
                if (currentX < secondPoint.getX())
                    while (!completed) { treeMatrix[currentY][currentX] = 1; if (currentX == secondPoint.getX()) completed = true; else currentX++; }
                else if (currentX > secondPoint.getX())
                    while (!completed) { treeMatrix[currentY][currentX] = 1; if (currentX == secondPoint.getX()) completed = true; else currentX--; }
            }
        }
        for (int i = 0; i < Points::getN(); i++)
            treeMatrix[Points::getMaxY() - points[i].getY()][points[i].getX()] = 2;
        printTreeMatrix(order);
    }

    int countTheLength(int order)
    {
        int length = 0;
        for (int i = 0; i < Points::getMaxY() + 1; i++)
            for (int j = 0; j < Points::getMaxX() + 1; j++)
                if (treeMatrix[i][j] == 1 || treeMatrix[i][j] == 2) length++;
        return length - 1;
    }

    void printTheLength(int order)
    {
        int length = countTheLength(order);
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
            cout << "Error! File not found!\n";
        print << "Length of tree " << order + 1 << " - " << length << endl << endl;
        print.close();
    }

    int** getRandom() { return connectionChromosome.getRandomArray(); }
    void changeVariantForMutant() { variantChromosome.changeArrayForMutant(); }
    void printRandomArray(int order) { connectionChromosome.printRandomArray(order); }
    void printOutArray(int order) { connectionChromosome.printOut(order); }
    void printVariantArray(int order) { variantChromosome.printVariantChromosome(order); }
    void printOrderArray(int order) { orderChromosome.printOrderChromosome(order); }
    void printOutAfterArray(int order) { connectionChromosome.printOutAfter(order); }
};

class Algorithm
{
public:
    static void mainAlgorithm()
    {
        unsigned long int min = 4294967000;
        unsigned long int oldmin = 4294967001;
        bool begin = true;
        int repeat = 1;
        int generation = 0;
        Points::formPoints();
        Species* species = new Species[30];

        while (repeat != 3)
        {
            generation++;
            Algorithm::nextGeneration(generation);

            if (begin)
            {
                for (int i = 0; i < 10; i++)
                {
                    species[i].setConnectionChromosome(i);
                    species[i].setVariantChromosome(i);
                    species[i].setOrderChromosome(i);
                    species[i].sortOutWithOrderArray(i);
                    species[i].setTreeMatrix(i);
                    species[i].treeBuilding(i);
                    species[i].printTheLength(i);
                }
            }
            else
            {
                for (int i = 0; i < 10; i++)
                {
                    species[i].printRandomArray(i);
                    species[i].printOutArray(i);
                    species[i].printVariantArray(i);
                    species[i].printOrderArray(i);
                    species[i].printOutAfterArray(i);
                    species[i].treeBuilding(i);
                    species[i].printTheLength(i);
                }
            }

            for (int i = 10; i < 20; i++)
            {
                int firstIndex, secondIndex;
                if (i % 2 == 0) { firstIndex = i - 10; secondIndex = i - 9; }
                else             { firstIndex = i - 10; secondIndex = i - 11; }
                species[i].setConnectionChromosomeForChild(i, species[firstIndex].getRandom(), species[secondIndex].getRandom());
                species[i].setVariantChromosome(i);
                species[i].setOrderChromosome(i);
                species[i].sortOutWithOrderArray(i);
                species[i].setTreeMatrix(i);
                species[i].treeBuilding(i);
                species[i].printTheLength(i);
            }

            for (int i = 20; i < 30; i++)
            {
                species[i] = species[i - 10];
                species[i].changeVariantForMutant();
                species[i].printRandomArray(i);
                species[i].printOutArray(i);
                species[i].printVariantArray(i);
                species[i].printOrderArray(i);
                species[i].printOutAfterArray(i);
                species[i].setTreeMatrix(i);
                species[i].treeBuilding(i);
                species[i].printTheLength(i);
            }

            species = sortTenMinTrees(species);
            min = Algorithm::countAndPrintTheMinimumAndOrder(species);
            if (min == oldmin) repeat++;
            else repeat = 1;
            if (repeat == 3)
            {
                cout << "Minimum tree length - " << min << endl;
                cout << "Total generations - " << generation << endl;
            }
            oldmin = min;
            begin = false;
        }
        delete[] species;
    }

    static Species* sortTenMinTrees(Species* species)
    {
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
            cout << "Error! File not found!\n";
        print << endl;
        int min = species[0].countTheLength(0);
        int treeNumber = 0;
        Species* newSpecies = new Species[30];
        for (int j = 0; j < 10; j++)
        {
            for (int i = 0; i < (30 - j); i++)
            {
                if (min > species[i].countTheLength(i))
                {
                    min = species[i].countTheLength(i);
                    treeNumber = i;
                }
                newSpecies[j] = species[treeNumber];
            }
            Species tmp = species[treeNumber];
            species[treeNumber] = species[29 - j];
            species[29 - j] = tmp;
            print << "Minimum tree - " << treeNumber + 1 << " length - " << newSpecies[j].countTheLength(j) << endl;
            min = species[0].countTheLength(0);
            treeNumber = 0;
        }
        print << endl;
        print.close();
        return newSpecies;
    }

    static void startOfProgram()
    {
        ofstream print("result.txt");
        if (!print.is_open())
            cout << "Error! File not found!" << endl;
        print << "--------------- PROGRAM START ---------------" << endl << endl;
        print.close();
    }

    static void nextGeneration(int generation)
    {
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
            cout << "Error! File not found!\n";
        print << "\n--------------- " << generation << " GENERATION ---------------\n\n";
        print.close();
    }

    static void endOfProgram()
    {
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
            cout << "Error! File not found!\n";
        print << "\n--------------- PROGRAM END ---------------";
        print.close();
    }

    static unsigned long int countAndPrintTheMinimumAndOrder(Species species[30])
    {
        ofstream print("result.txt", ios_base::app);
        if (!print.is_open())
            cout << "Error! File not found!\n";
        unsigned long int min = species[0].countTheLength(0);
        int number = 0;
        for (int i = 0; i < 10; i++)
        {
            if (min > species[i].countTheLength(i))
            {
                min = species[i].countTheLength(i);
                number = i;
            }
        }
        species[number].printRandomArray(number);
        species[number].printOutArray(number);
        species[number].printVariantArray(number);
        species[number].printOrderArray(number);
        species[number].printOutAfterArray(number);
        species[number].treeBuilding(number);
        print << "Minimum tree length this generation - " << min << endl;
        print.close();
        return min;
    }
};

int main()
{
    srand(time(0));
    Algorithm::startOfProgram();
    Algorithm::mainAlgorithm();
    Algorithm::endOfProgram();
    return 0;
}

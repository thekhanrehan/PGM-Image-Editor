#include <iostream>
#include<fstream>
#include<string>
#include<vector>
#include <cmath>
#include<cstdlib>
using namespace std;

struct ImageV {
    vector < vector<int>> ImageData;
    int Columns, Rows, MaxGray;
    string ImageFile;
    string Comment;
    bool ImageLoaded = false;
    bool ImageModified = false;

    int loadImage(string ImageName) {
        // Try to open the file for reading data
        ifstream FCIN(ImageName);
        if (!FCIN.is_open())
            return -1;

        string MagicNumber;
        // Read Magic Number and check format
        getline(FCIN, MagicNumber);
        if (MagicNumber != "P2") {
            FCIN.close();
            return -2;
        }

        // Read and Save Existing Optional Comment
        if (FCIN.peek() == '#')
            getline(FCIN, Comment);

        //Read cols, rows and max maxGray _Create_lock_level_ information
        FCIN >> Columns >> Rows >> MaxGray;

        // Create a dynamic 2D array using vector
        ImageData = vector<vector<int>>(Rows, vector<int>(Columns));

        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
                FCIN >> ImageData[r][c];
        // Check if entire image has been loaded
        if (FCIN.fail())
            return -3;

        FCIN.close();
        ImageFile = ImageName;
        ImageLoaded = true;
        ImageModified = false;
        return 0;
    }

    int saveImage(string FileName) {
        if (!ImageLoaded)
            return -2;
        // Open File
        ofstream FCOUT(FileName);

        if (!FCOUT.is_open())
            return -1;
        // Write Magic number, Comment, Cols, Rows and Max Gray level in the PGM file
        FCOUT << "P2\n# Image created by a C++ program\n"
            << Columns << " " << Rows << endl << MaxGray << endl;
        //Write Data in Files
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++)
                FCOUT << ImageData[r][c] << " ";
            FCOUT << endl;
        }
        //Close File
        FCOUT.close();
        ImageModified = false;
        return 0;
    }

    int saveImage() {
        //Default Save Image: Overwrite the Source File
        return saveImage(ImageFile);
    }

    // A Useful function to check if the given row and coluns are within range

    bool InRange(int r, int c) {
        if (0 <= r && r < Rows && 0 <= c && c < Columns)
            return true;
        return false;
    }

    void Negative() {
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                ImageData[r][c] = MaxGray - ImageData[r][c];
            }
        }
        return;
    }

    void ChangeB(double Mul = 1, int Add = 0) {
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                int value = ImageData[r][c] * Mul + Add;

                if (value > MaxGray) value = MaxGray;
                if (value < 0)       value = 0;

                ImageData[r][c] = value;
            }
        }
    }

    void RotateFull(double theta) {
        // Rotate the entire image using inverse mapping 
        // Make sure the entire image remains within the view after rotation

        theta = -3.141592653589793 / 180 * theta;

        double ct = cos(theta);
        double st = sin(theta);

        int NR = ceil(abs(Rows * ct) + abs(Columns * st));
        int NC = ceil(abs(Columns * ct) + abs(Rows * st));

        vector<vector<int>> I(NR, vector<int>(NC));

        double oldR = (Rows - 1) / 2.0;
        double oldC = (Columns - 1) / 2.0;

        double newR = (NR - 1) / 2.0;
        double newC = (NC - 1) / 2.0;

        for (int r = 0; r < NR; r++)
        {
            for (int c = 0; c < NC; c++)
            {
                double R = r - newR;

                double C = c - newC;

                double nr = R * ct - C * st;

                double nc = R * st + C * ct;

                int sourceR = round(nr + oldR);

                int sourceC = round(nc + oldC);

                if (InRange(sourceR, sourceC)) {
                    I[r][c] = ImageData[sourceR][sourceC];
                }
            }
        }

        ImageData = I;
        Rows = NR;
        Columns = NC;
        ImageModified = true;

    }

    void RotateClip(double theta) {
        // Rotate the entire image using inverse mapping 
        // Clip the image if not in range

        theta = -3.1415 / 180 * theta;
        double ct = cos(theta);
        double st = sin(theta);

        vector<vector<int>> I = vector<vector<int>>(Rows + 1, vector<int>(Columns + 1));

        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                int nr = r * ct - c * st;
                int nc = r * st + c * ct;
                if (InRange(nr, nc))
                    I[r][c] = ImageData[nr][nc];
            }
        }
        ImageData = I;
        return;
    }

    void StretchContrast() {
        // In linear contrast streatching the new intensity value is computed using fornula
        // MaxGray * (OldValue - MinVlaue)/(MaxValue - MinValue)
        //MinValue/MaxValue if overall minimum/maximum value in the entire image
        int min = ImageData[0][0], max = ImageData[0][0];
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                if (ImageData[r][c] > max)
                {
                    max = ImageData[r][c];
                }
                if (ImageData[r][c] < min)
                {
                    min = ImageData[r][c];
                }
            }
        }
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                if (!(max == min))
                {
                    ImageData[r][c] = (ImageData[r][c] - min) * MaxGray / (max - min);
                }
            }
        }
        ImageModified = true;

        return;
    }

    void VFlip() {
        // reflection in the y-axis: left <-> right (swap columns)
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns / 2; c++) {
                int T = ImageData[r][c];
                ImageData[r][c] = ImageData[r][Columns - c - 1];
                ImageData[r][Columns - c - 1] = T;
            }
        }
        ImageModified = true;
    }

    void HFlip() {
        // reflection in the x-axis: top <-> bottom (swap rows)
        for (int r = 0; r < Rows / 2; r++) {
            for (int c = 0; c < Columns; c++) {
                int T = ImageData[r][c];
                ImageData[r][c] = ImageData[Rows - r - 1][c];
                ImageData[Rows - r - 1][c] = T;
            }
        }
        ImageModified = true;
    }

    void Crop(int Left, int Top, int Right, int bottom) {
        // modify the image data so that it is croped part of the image
        if (Left < 0 || Top < 0 || Right > Columns || bottom > Rows ||
            Right <= Left || bottom <= Top)
            return;                                   

        int NR = bottom - Top;
        int NC = Right - Left;
        vector<vector<int>> I(NR, vector<int>(NC));

        for (int r = 0; r < NR; r++)
            for (int c = 0; c < NC; c++)
                I[r][c] = ImageData[r + Top][c + Left];

        ImageData = I;
        Rows = NR;
        Columns = NC;
        ImageModified = true;

    }

    void Scale(double Ratio) {
        Resize(Rows * Ratio, Columns * Ratio);

    }

    void Resize(int NR, int NC) {
        // Resize the image so that it has given number of rows (NR) and columns(NC)   
        // Using the reverse mapping from the target image to source

        double RRatio = Rows / (double)NR, CRatio = Columns / (double)NC;

        vector<vector<int>> I = vector<vector<int>>(NR + 1, vector<int>(NC + 1));

        for (int r = 0; r < NR; r++)
            for (int c = 0; c < NC; c++) {
                int R = r * RRatio, C = c * CRatio;
                if (InRange(R, C))
                    I[r][c] = ImageData[R][C];
            }

        ImageData = I;
        Rows = NR;
        Columns = NC;
        return;
    }

    void Threshold(int T) {
        // Apply a threshold so that intensity value greater than threshold 
        // is set to MaxGray and intensity less than or equal to threshold becoms 0
        // i.e. Image becomes binary (Two intensity levels only)
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                if (ImageData[r][c] > T)
                {
                    ImageData[r][c] = MaxGray;
                }
                    
                else
                    ImageData[r][c] = 0;
            }
        }
        ImageModified = true;

    }

    void IntensityClip(int LowRange, int HighRange) {
        // For the entire image the intensity greate than HighRange is set to HighRange
        //and the intensity less than lowRange is set to LowRange
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                if (ImageData[r][c] > HighRange)
                    ImageData[r][c] = HighRange;
                else if(ImageData[r][c] < LowRange)
                    ImageData[r][c] = LowRange;
            }
        }
        return;
    }

    void sortArray(vector<int>& arr, int n)
    {
        int min;
        for (int i = 0; i < n; i++)           //USING SELECTION SORT: more efficient and less comparisons
        {
            min = i;
            for (int j = 1 + i; j < n; j++)
            {
                if (arr[min] > arr[j])
                {
                    min = j;
                }
            }
            if (min != i)
            {
                arr[i] = arr[i] + arr[min];
                arr[min] = arr[i] - arr[min];
                arr[i] = arr[i] - arr[min];
            }
        }
    }

    void MedianFilter(int NeighborhoodSize) {
        int k = NeighborhoodSize / 2;
        vector<vector<int>> temp = ImageData;
        for (int i = k; i < (Rows - k); i++)
        {
            for (int j = k; j < (Columns - k); j++)
            {
                vector<int> window;
                for (int a = -k; a <= k; a++)
                    for (int b = -k; b <= k; b++)
                        window.push_back(temp[i + a][j + b]);
                sortArray(window, window.size());
                ImageData[i][j] = window[window.size() / 2];
            }
        }
    }

    void MaxFilter(int NeighborhoodSize) {
        int k = NeighborhoodSize / 2;
        vector<vector<int>> temp = ImageData;
        for (int i = k; i < (Rows - k); i++)
        {
            for (int j = k; j < (Columns - k); j++)
            {
                vector<int> window;
                for (int a = -k; a <= k; a++)
                    for (int b = -k; b <= k; b++)
                        window.push_back(temp[i + a][j + b]);
                sortArray(window, window.size());
                ImageData[i][j] = window[window.size() - 1];
            }
        }
    }

    void MinFilter(int NeighborhoodSize) {
        int k = NeighborhoodSize / 2;
        vector<vector<int>> temp = ImageData;
        for (int i = k; i < (Rows - k); i++)
        {
            for (int j = k; j < (Columns - k); j++)
            {
                vector<int> window;
                for (int a = -k; a <= k; a++)
                    for (int b = -k; b <= k; b++)
                        window.push_back(temp[i + a][j + b]);
                sortArray(window, window.size());
                ImageData[i][j] = window[0];
            }
        }
    }

    int ApplyFilter(vector<vector<double>> FilterMask, int i, int j, int totalrows) {
        // Apply the given special filter on this image at row i column j
        double S = 0;
        int half = totalrows / 2;

        if (i < half || i >= Rows - half || j < half || j >= Columns - half)
        {
            return ImageData[i][j];
        }

      
        for (int a = 0; a < totalrows; a++)
            for (int b = 0; b < totalrows; b++)

                S = S + FilterMask[a][b] * ImageData[i + a - half][j + b - half];

        if (S > MaxGray) 
            S = MaxGray;
        if (S < 0)       
            S = 0;

       
        return (int)S;
    }


    void SpatialFilter(vector<vector<double>> FilterMask, int size) {
        vector<vector<int>> copyImageData(Rows, vector<int>(Columns));
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                copyImageData[r][c] = ApplyFilter(FilterMask, r, c,size);
            }
        }
        ImageData = copyImageData;
    }

    void H_Cat(ImageV& Second) {
        int newCols = Columns + Second.Columns;
        int newRows;
        if (Rows > Second.Rows)
        {
            newRows = Rows;
        }
        else
        {
            newRows = Second.Rows;
        }
        vector<vector<int>> temp(newRows, vector<int>(newCols));
        for (int i = 0; i < Second.Rows; i++)
        {
            for (int j = 0; j < Second.Columns; j++)
            {
                temp[i][j] = Second.ImageData[i][j];
            }
        }
        for (int i = 0; i < Rows; i++)
        {
            for (int j = 0; j < Columns; j++)
            {
                temp[i][j + Second.Columns] = ImageData[i][j];
            }
        }
        ImageData = temp;
        Rows = newRows;
        Columns = newCols;
    }

    void V_Cat(ImageV& Second) {
        int newRows = Rows + Second.Rows;
        int newCols;
        if (Columns > Second.Columns)
        {
            newCols = Columns;
        }
        else
        {
            newCols = Second.Columns;
        }
        vector<vector<int>> temp(newRows, vector<int>(newCols));
        for (int i = 0; i < Rows; i++)
        {
            for (int j = 0; j < Columns; j++)
            {
                temp[i][j] = ImageData[i][j];
            }
        }

        for (int i = Rows; i < newRows; i++)
        {
            for (int j = 0; j < Second.Columns; j++)
            {
                temp[i][j] = Second.ImageData[i - Rows][j];
            }
        }
        ImageData = temp;
        Rows = newRows;
        Columns = newCols;
    }

    int Blend(ImageV& Second, ImageV& Target, double Alpha) {
        //Blend This image and the second image and copy the result 
        // in the Target image where 0<=Alpha<=1 is a blending factor
        // In this case Target = Alpha*This image + (1-Alpha)*Second image
        // Dont forget to resize the second image to have the same size as this image
        if (Alpha < 0 || Alpha > 1) 
            return -1;
        ImageV S = Second;                                   
        if (S.Rows != Rows || S.Columns != Columns) 
            S.Resize(Rows, Columns);
        vector<vector<int>> R(Rows, vector<int>(Columns));
        for (int i = 0; i < Rows; i++)
            for (int j = 0; j < Columns; j++)
                R[i][j] = (int)(Alpha * ImageData[i][j] + (1 - Alpha) * S.ImageData[i][j]);
        Target.ImageData = R;                              
        Target.Rows = Rows; Target.Columns = Columns; Target.MaxGray = MaxGray;
        Target.ImageLoaded = true; Target.ImageModified = true;
        return 0;
    }

    void CrossFade(ImageV& Second, double Step, string OutputPath = "") {
        // This function will crossfade the this image and second image and store each image 
        // in the path specified the parameter OutputPath 
        if (Step <= 0 || Step > 1) return;
        int count = (int)round(1.0 / Step);
        ImageV frame;
        for (int i = 0; i <= count; i++) {                  
            double alpha = max(0.0, 1.0 - i * Step);       
            Blend(Second, frame, alpha);
            frame.saveImage(OutputPath + "final" + to_string(i) + ".pgm");
        }

    }

    void Subtract(ImageV& Second) {
        ImageV Second2 = Second;
        Second2.Resize(Rows, Columns);
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                ImageData[r][c] = ImageData[r][c] - Second2.ImageData[r][c];
                if (ImageData[r][c] < 0)
                    ImageData[r][c] = 0;
            }
        }
        ImageModified = true;

    }

    double Similarity(ImageV& Tamplate) {
        //Compute similarity (cosine) between the template and this image
        double ANS = 0;
        ImageV T = Tamplate;
        T.Resize(Rows, Columns);
        double dot = 0, na = 0, nb = 0;
        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++) {
                double a = ImageData[r][c], b = T.ImageData[r][c];
                dot += a * b;
                na += a * a;
                nb += b * b;
            }
        if (na == 0 || nb == 0) 
            return 0;
        ANS = dot / (sqrt(na) * sqrt(nb));
   
        return ANS;
    }
    int Classify(ImageV& AVE, ImageV& Template) {
        // Write code that will classify the image as a male or female face
        // Assume that the function will be used only for a frontal mugshort
        // This function will subtract an average image from the main image
        // and then compute cosine similarity of resulting image with a reference 
        //template image of a male. The image will be classified as a male is similarity 
        // value is large enough
        ImageV D = *this;          // work on a copy
        D.Subtract(AVE);
        double s = D.Similarity(Template);
        if (s > 0.5) return 1;     // male
        return 0;                  // female
      
    }
};



const int MaxMenuChoices = 20;

struct MenuChoice {
    string Text;
    int choiceID;
    int subMenuIndex;
    MenuChoice() {
        Text = "";
        subMenuIndex = -1;
        choiceID = -1;
    }
};

struct Menu {
    string MenuTitle;
    MenuChoice MenuChoices[MaxMenuChoices];
    int MenuSize = 0;

    void Present() {
        if (MenuSize == 0) {
            cout << "Menu under construction" << endl;
            return;
        }
        cout << "\n----------------------------\n";
        cout << "\t" << MenuTitle << endl;
        for (int i = 0; i < MenuSize; i++) {
            cout << i + 1 << ": " << MenuChoices[i].Text;
            if (MenuChoices[i].subMenuIndex >= 0)
                cout << "*";
            cout << endl;
        }
    }

    int getChoice() {
        int Choice;
        cout << "Make a Choice {Enter Menu Item ID}: ";
        if (!(cin >> Choice)) {          // non-numeric input
            cin.clear();
            cin.ignore(10000, '\n');
            return -1;
        }
        return Choice;
    }

    int PresentMenu() {
        bool InvalidChoice = false;
        int Choice;
        if (MenuSize == 0)
            return -1;
        do {
            Present();
            if (InvalidChoice)
                cout << "Make a valid choice between " << 1
                << " and " << MenuSize << endl;
            Choice = getChoice();
            if (Choice < 1 || Choice > MenuSize)
                InvalidChoice = true;
        } while ((Choice < 1) || (Choice > MenuSize));
        return Choice;
    }
};

struct NestedMenu {
    Menu Menues[30];
    int MenuCount = 0;

    int getNextLevel(string S) {
        int NextLevel = 0;
        while (NextLevel < (int)S.length() && S[NextLevel] == '\t')
            NextLevel++;
        return NextLevel;
    }

    void LoadMenu(string MenuFile) {
        ifstream IN(MenuFile);
        if (!IN) {
            cout << "No Menu File" << endl;
            return;
        }
        int Level = 0, MenuID = 0;
        int SP = 0, MenuStack[15] = { 0 };
        int ItemID;
        string MenuItem;
        int NextLevel;
        int ItemCount = 0;

        if (getline(IN, MenuItem)) {
            if (!MenuItem.empty() && MenuItem.back() == '\r') MenuItem.pop_back();
            Menues[MenuID].MenuTitle = MenuItem;
        }

        while (getline(IN, MenuItem)) {
            if (!MenuItem.empty() && MenuItem.back() == '\r') MenuItem.pop_back();
            if (MenuItem.length() < 4) continue;          // skip blank lines

            NextLevel = getNextLevel(MenuItem);
            MenuItem.erase(0, NextLevel);
            ItemID = stoi(MenuItem.substr(MenuItem.length() - 3));
            MenuItem.erase(MenuItem.length() - 3);

            if (NextLevel < Level) {
                ItemCount = Menues[MenuID].MenuSize++;
                Menues[MenuID].MenuChoices[ItemCount].Text = "Back ";
                Menues[MenuID].MenuChoices[ItemCount].subMenuIndex = MenuStack[SP - 1];
                Level += (NextLevel - Level);
                MenuID = MenuStack[--SP];
                ItemCount = Menues[MenuID].MenuSize++;
                Menues[MenuID].MenuChoices[ItemCount].Text = MenuItem;
                Menues[MenuID].MenuChoices[ItemCount].choiceID = ItemID;
            }
            else if (NextLevel > Level) {
                Level++;
                Menues[MenuID].MenuChoices[ItemCount].subMenuIndex = MenuCount + 1;
                MenuID = MenuStack[++SP] = ++MenuCount;
                ItemCount = Menues[MenuID].MenuSize;
                Menues[MenuID].MenuTitle = MenuItem;
            }
            else {
                ItemCount = Menues[MenuID].MenuSize++;
                Menues[MenuID].MenuChoices[ItemCount].Text = MenuItem;
                Menues[MenuID].MenuChoices[ItemCount].choiceID = ItemID;
            }
        }
        IN.close();
    }

    NestedMenu(string FileName) {
        LoadMenu(FileName);
    }

    int presentMenu() {
        int choice;
        int MenuID;
        int subMenuIndex = 0;
        do {
            MenuID = subMenuIndex;
            choice = Menues[MenuID].PresentMenu() - 1;
            subMenuIndex = Menues[MenuID].MenuChoices[choice].subMenuIndex;
        } while (subMenuIndex > -1);
        return Menues[MenuID].MenuChoices[choice].choiceID;
    }
};
vector<vector<double>> MakeMask(int id) {
    if (id == 33) return vector<vector<double>>(3, vector<double>(3, 1.0 / 9));  // blur
    if (id == 34) return { {0,-1,0}, {-1,5,-1}, {0,-1,0} };                      // sharpen
    return { {-1,-1,-1}, {-1,8,-1}, {-1,-1,-1} };                                 // edges
}

bool fileExists(string path)
{
    ifstream f(path);
    return f.is_open();
}

string findIrfanView()
{
    string places[4] = {
        "C:\\Program Files\\IrfanView\\i_view64.exe",
        "C:\\Program Files (x86)\\IrfanView\\i_view32.exe",
        "C:\\Program Files\\IrfanView\\i_view32.exe",
        "C:\\Program Files (x86)\\IrfanView\\i_view64.exe"
    };
    for (int k = 0; k < 4; k++)
        if (fileExists(places[k]))
            return places[k];
    return "";
}

void viewImage(string file)
{
    string viewer = findIrfanView();
    if (viewer == "")
    {
        cout << "IrfanView was not found. Open " << file << " manually." << endl;
        return;
    }
    string command = "start \"\" \"" + viewer + "\" \"" + file + "\"";
    system(command.c_str());
}

int main() {
    NestedMenu M("Data.txt");
    if (M.Menues[0].MenuSize == 0) {
        cout << "Could not load menu file\n";
        return 1;
    }

    ImageV Img[3];   // 0 = main image, 1 = second image / average face, 2 = template
    int choice;

    do {
        choice = M.presentMenu();

        bool needsMain = (choice == 2 || choice == 3 || (choice >= 10 && choice <= 51));
        bool needsSecond = ((choice >= 40 && choice <= 44) || choice == 50 || choice == 51);
        bool needsThird = (choice == 51);

        if ((needsMain && !Img[0].ImageLoaded) ||
            (needsSecond && !Img[1].ImageLoaded) ||
            (needsThird && !Img[2].ImageLoaded)) {
            cout << "Load the required image(s) first (slot 1 = main, 2 = second, 3 = template).\n";
            continue;
        }

        switch (choice) {
        case 1: {
            int slot; string name;
            cout << "Slot (1 = main, 2 = second, 3 = template): "; cin >> slot;
            if (slot < 1 || slot > 3) { 
                cout << "Invalid slot.\n"; break; 
            }
            cout << "File name: "; cin >> name;
            int r = Img[slot - 1].loadImage(name);
            if (r == 0)       
                cout << "Loaded.\n";
            else if (r == -1) 
                cout << "Cannot open file.\n";
            else if (r == -2) 
                cout << "Not a P2 PGM file.\n";
            else              
                cout << "File is incomplete or corrupt.\n";
            break;
        }
        case 2:
            cout << (Img[0].saveImage() == 0 ? "Saved.\n" : "Save failed.\n");
            break;
        case 3: {
            string name; cout << "Save as: "; 
            cin >> name;
            cout << (Img[0].saveImage(name) == 0 ? "Saved.\n" : "Save failed.\n");
            break;
        }
        case 4: {
            int slot;
            cout << "Which image to view (1 = main, 2 = second, 3 = template): ";
            cin >> slot;
            if (slot < 1 || slot > 3 || !Img[slot - 1].ImageLoaded) {
                cout << "That image is not loaded.\n";
                break;
            }
            string temp = "temp_view.pgm";
            if (Img[slot - 1].saveImage(temp) == 0)
                viewImage(temp);
            else
                cout << "Could not create the preview file.\n";
            break;
        }

        case 10: Img[0].Negative(); cout << "Done.\n"; break;
        case 11: {
            double m; int a;
            cout << "Multiplier and offset: "; 
            cin >> m >> a;
            Img[0].ChangeB(m, a); cout << "Done.\n"; break;
        }
        case 12: Img[0].StretchContrast(); cout << "Done.\n"; break;
        case 13: {
            int t; cout << "Threshold: "; 
            cin >> t;
            Img[0].Threshold(t); cout << "Done.\n"; break;
        }
        case 14: {
            int lo, hi; cout << "Low and high: "; 
            cin >> lo >> hi;
            Img[0].IntensityClip(lo, hi); cout << "Done.\n"; break;
        }

        case 20: {
            double a; cout << "Angle (degrees): "; 
            cin >> a;
            Img[0].RotateClip(a); cout << "Done.\n"; break;
        }
        case 21: {
            double a; cout << "Angle (degrees): "; cin >> a;
            Img[0].RotateFull(a); cout << "Done.\n"; break;
        }
        case 22: Img[0].VFlip(); cout << "Done.\n"; break;   // left <-> right
        case 23: Img[0].HFlip(); cout << "Done.\n"; break;   // top <-> bottom
        case 24: {
            int l, t, r, b; cout << "Left Top Right Bottom: "; cin >> l >> t >> r >> b;
            Img[0].Crop(l, t, r, b); cout << "Done (ignored if the values were invalid).\n"; break;
        }
        case 25: {
            double s; cout << "Scale ratio: "; cin >> s;
            Img[0].Scale(s); cout << "Done.\n"; break;
        }
        case 26: {
            int nr, nc; cout << "New rows and columns: "; cin >> nr >> nc;
            Img[0].Resize(nr, nc); cout << "Done.\n"; break;
        }

        case 30: {
            int n; cout << "Neighborhood size (odd): "; cin >> n;
            Img[0].MedianFilter(n); cout << "Done.\n"; break;
        }
        case 31: {
            int n; cout << "Neighborhood size (odd): "; cin >> n;
            Img[0].MaxFilter(n); cout << "Done.\n"; break;
        }
        case 32: {
            int n; cout << "Neighborhood size (odd): "; cin >> n;
            Img[0].MinFilter(n); cout << "Done.\n"; break;
        }
        case 33: case 34: case 35:
            Img[0].SpatialFilter(MakeMask(choice), 3);
            cout << "Done.\n";
            break;

        case 40: Img[0].H_Cat(Img[1]); cout << "Done.\n"; break;
        case 41: Img[0].V_Cat(Img[1]); cout << "Done.\n"; break;
        case 42: {
            double a; cout << "Alpha (0..1): "; cin >> a;
            Img[0].Blend(Img[1], Img[0], a);
            cout << "Done.\n"; break;
        }
        case 43: {
            double step; string path;
            cout << "Step (e.g. 0.1) and output prefix (e.g. C:\\Data\\): ";
            cin >> step >> path;
            if (step <= 0 || step > 1) { 
                cout << "Step must be in (0,1].\n"; break; 
            }
            Img[0].CrossFade(Img[1], step, path);
            cout << "Frames saved.\n"; break;
        }
        case 44: Img[0].Subtract(Img[1]); cout << "Done.\n"; break;

        case 50: cout << "Similarity: " << Img[0].Similarity(Img[1]) << endl; break;
        case 51: cout << (Img[0].Classify(Img[1], Img[2]) == 1 ? "Male\n" : "Female\n"); break;

        case 99: cout << "Goodbye.\n"; break;
        default: cout << "Not implemented.\n";
        }

    } while (choice != 99);

    return 0;
}
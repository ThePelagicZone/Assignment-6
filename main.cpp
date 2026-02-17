//----------------------------------------------------------
// CS161 Assignment Starter Code
// Copyright Andrew Scholer (ascholer@chemeketa.edu)
// Neither this code, nor any works derived from it
//    may be republished without approval.
//----------------------------------------------------------

#include <iostream>
#include <string>

using namespace std;



string getImageSource(string tag) {
  string key = "source=\"";
  size_t startPos = tag.find(key) + key.length();

  size_t endPos = tag.find ("\"",startPos);

  return tag.substr(startPos,endPos - startPos);
}
string underscoresToSpaces(string str) {
  string result = str;
  for (int i =0; i < result.length(); i++) {
    if (result[i] == '_') {
      result[i] = ' ';
    }
  }
  return result;
}

int getImageWidth(string tag) {
  string key = "width=\"";
  size_t startPos = tag.find(key) + key.length();
  size_t endPos = tag.find("px\"",startPos);

  string widthStr = tag.substr(startPos,endPos - startPos);
  return stoi(widthStr);
}

int getImageHeight(string tag){
  string key = "height=\"";
  size_t startPos = tag.find(key) + key.length();
  size_t endPos = tag.find("px",startPos);

  string heightStr = tag.substr(startPos,endPos - startPos);
  return stoi(heightStr);
}

int getVerticalPadding(string tag) {
  string key = "padding=\"";
    size_t startPos = tag.find(key);

    if (startPos == string::npos) {
      return 0;
    }

    startPos += key.length();
    size_t endPos = tag.find("px",startPos);
    string val = tag.substr(startPos, endPos - startPos);
    return stoi(val);
}
int getHorizontalPadding(string tag) {
  string key = "padding=\"";
  size_t startPos = tag.find(key);

  if (startPos == string :: npos) {
    return 0;
  }

  startPos += key.length();
  size_t firstPx = tag.find("px",startPos);
  size_t closingq = tag.find("\"",startPos);

  size_t secondPx = tag.find("px",firstPx + 2);

  if (secondPx != string :: npos && secondPx < closingq) {
    size_t spacePos = tag.find (" ",firstPx);
    string val = tag.substr(spacePos + 1,secondPx - (spacePos + 1));
    return stoi(val);
  } else {
    string val = tag.substr(startPos, firstPx - startPos);
    return stoi(val);
  }
}

int main()
{
    cout << "Enter a tag: ";
    string tag;
    getline(cin, tag);  // read a full line of input including spaces

    // Some sample inputs you can copy-paste to test your main
    // <image source="puppy.jpg" width="100px" height="200px">
    // <image source="cat_pounce.gif" height="400px" width="300px" padding="10px">
    // <image width="400px" height="250px" padding="10px 5px" source="little_red_snake.mpeg">

    cout << "Tag:" << tag << endl;
    
    string raw = getImageSource(tag);
    string clean = underscoresToSpaces(raw);

    int width = getImageWidth(tag);
    int height = getImageHeight(tag);
    int vPadding = getVerticalPadding(tag);
    int hPadding = getHorizontalPadding(tag);

    int finalWidth = width + (2 * hPadding);
    int finalHeight = height + (2 * vPadding);

    cout << "Filename: " << raw << " (" << clean << ")" << endl;
    cout << "Width: " << width << endl; 
    cout << "Height: " << height << endl;
    cout << "Vertical Padding: " << vPadding << endl;
    cout << "Horizontal Padding: " << hPadding << endl;
    cout << "Final; Dimensions: " << finalWidth << "x" << finalHeight << endl;

    return 0;  
}


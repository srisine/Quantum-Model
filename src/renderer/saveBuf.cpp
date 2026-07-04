#include "saveBuf.h"

void saveScreenshot(const std::string& filename, int width, int height) {
    std::vector<unsigned char> pixels(3 * width * height);

    glPixelStorei(GL_PACK_ALIGNMENT, 1); 
    glReadPixels(0, 0, width, height, GL_BGR, GL_UNSIGNED_BYTE, pixels.data());

    unsigned char bmpFileHeader[14] = {
        'B','M',    
        0,0,0,0,    
        0,0, 0,0,   
        54,0,0,0    
    };
    
    unsigned char bmpInfoHeader[40] = {
        40,0,0,0,   
        0,0,0,0,   
        0,0,0,0,   
        1,0,       
        24,0,       
        0,0,0,0,    
        0,0,0,0,    
        0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0 
    };

    int fileSize = 54 + (3 * width * height);
    bmpFileHeader[2] = (unsigned char)(fileSize);
    bmpFileHeader[3] = (unsigned char)(fileSize >> 8);
    bmpFileHeader[4] = (unsigned char)(fileSize >> 16);
    bmpFileHeader[5] = (unsigned char)(fileSize >> 24);

    bmpInfoHeader[4] = (unsigned char)(width);
    bmpInfoHeader[5] = (unsigned char)(width >> 8);
    bmpInfoHeader[6] = (unsigned char)(width >> 16);
    bmpInfoHeader[7] = (unsigned char)(width >> 24);

    bmpInfoHeader[8] = (unsigned char)(height);
    bmpInfoHeader[9] = (unsigned char)(height >> 8);
    bmpInfoHeader[10] = (unsigned char)(height >> 16);
    bmpInfoHeader[11] = (unsigned char)(height >> 24);

    std::ofstream file(filename, std::ios::out | std::ios::binary);
    if (file.is_open()) {
        file.write((char*)bmpFileHeader, 14);
        file.write((char*)bmpInfoHeader, 40);
        file.write((char*)pixels.data(), pixels.size());
        file.close();
        std::cout << "Successfully rendered image out to : " << filename << std::endl;
    } else {
        std::cerr << "Failed to export image file!!!!" << std::endl;
    }
}

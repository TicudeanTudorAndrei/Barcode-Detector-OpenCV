# Barcode Detection & Localization (OpenCV, C++)

This project implements a **simple barcode detection and localization pipeline** using **C++ and OpenCV**. Given an input image, the program processes it step by step to **detect and outline barcode regions** using classical image processing techniques.

The goal of this project is educational: to understand how gradients, filtering, morphology, and connected components can be combined to solve a simple computer vision task.

---

## Project Overview

The application loads an image, applies a sequence of image processing operations, and finally **draws bounding boxes around detected barcode-like regions**.

Rather than using machine learning, the solution relies entirely on **traditional computer vision techniques**, making it ideal for learning OpenCV fundamentals.

Custom implementations for:
- Grayscale conversion
- Sobel gradient computation
- Gaussian filtering
- Morphological operations
- Connected component bounding boxes

---

## Processing Pipeline

![Pipeline](images/pipeline.jpg)

1. **Image Loading**
   - Read an image from disk
   - Display original image and image dimensions

2. **Grayscale Conversion**
   - Convert the RGB image to grayscale for easier processing

3. **Sobel Gradient**
   - Apply Sobel operator to emphasize strong vertical edges  
   - Barcodes typically contain dense vertical lines

4. **Gaussian Filtering**
   - Smooth the gradient image to reduce noise

5. **Adaptive Thresholding**
   - Convert the filtered gradient image into a binary image

6. **Morphological Closing**
   - Close small gaps between barcode lines to form solid regions

7. **Dilation & Erosion**
   - Repeated dilation to strengthen connected components  
   - Final erosion to clean up excessive growth

8. **Connected Components Analysis**
   - Extract bounding boxes around detected regions

9. **Visualization**
   - Draw rectangles around detected barcode regions on the original image

---

## How to Run

1. Build the project with OpenCV properly linked
2. Run the application
3. Insert 13 to test the app and 0/1 to see partial steps or just the resuts
4. Select an image containing a barcode when prompted
5. View result

![Run](images/run.jpg)

---

## Educational Focus

This project was built to practice and understand:

- Low-level image processing in OpenCV
- Edge detection and gradient-based feature extraction
- Morphological operations
- Connected component analysis
- Practical barcode localization without ML

---

## Notes

- The algorithm works best on images with clear, high-contrast barcodes
- It is not designed for decoding barcode values, only **detecting and outlining them**
- Parameters may need tuning depending on image resolution and lighting

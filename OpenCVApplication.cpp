// OpenCVApplication.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "common.h"
#include <opencv2/core/utils/logger.hpp>
#include <iostream>
#include <opencv2/opencv.hpp>
using namespace cv;
using namespace std;
wchar_t* projectPath;

void testOpenImage()
{
	char fname[MAX_PATH];
	while(openFileDlg(fname))
	{
		Mat src;
		src = imread(fname);
		imshow("image",src);
		waitKey();
	}
}

void testOpenImagesFld()
{
	char folderName[MAX_PATH];
	if (openFolderDlg(folderName)==0)
		return;
	char fname[MAX_PATH];
	FileGetter fg(folderName,"bmp");
	while(fg.getNextAbsFile(fname))
	{
		Mat src;
		src = imread(fname);
		imshow(fg.getFoundFileName(),src);
		if (waitKey()==27) //ESC pressed
			break;
	}
}

void testImageOpenAndSave()
{
	_wchdir(projectPath);

	Mat src, dst;

	src = imread("Images/Lena_24bits.bmp", IMREAD_COLOR);	// Read the image

	if (!src.data)	// Check for invalid input
	{
		printf("Could not open or find the image\n");
		return;
	}

	// Get the image resolution
	Size src_size = Size(src.cols, src.rows);

	// Display window
	const char* WIN_SRC = "Src"; //window for the source image
	namedWindow(WIN_SRC, WINDOW_AUTOSIZE);
	moveWindow(WIN_SRC, 0, 0);

	const char* WIN_DST = "Dst"; //window for the destination (processed) image
	namedWindow(WIN_DST, WINDOW_AUTOSIZE);
	moveWindow(WIN_DST, src_size.width + 10, 0);

	cvtColor(src, dst, COLOR_BGR2GRAY); //converts the source image to a grayscale one

	imwrite("Images/Lena_24bits_gray.bmp", dst); //writes the destination to file

	imshow(WIN_SRC, src);
	imshow(WIN_DST, dst);

	waitKey(0);
}

void testNegativeImage()
{
	char fname[MAX_PATH];
	while(openFileDlg(fname))
	{
		double t = (double)getTickCount(); // Get the current time [s]
		
		Mat src = imread(fname,IMREAD_GRAYSCALE);
		int height = src.rows;
		int width = src.cols;
		Mat dst = Mat(height,width,CV_8UC1);
		// Accessing individual pixels in an 8 bits/pixel image
		// Inefficient way -> slow
		for (int i=0; i<height; i++)
		{
			for (int j=0; j<width; j++)
			{
				uchar val = src.at<uchar>(i,j);
				uchar neg = 255 - val;
				dst.at<uchar>(i,j) = neg;
			}
		}

		// Get the current time again and compute the time difference [s]
		t = ((double)getTickCount() - t) / getTickFrequency();
		// Print (in the console window) the processing time in [ms] 
		printf("Time = %.3f [ms]\n", t * 1000);

		imshow("input image",src);
		imshow("negative image",dst);
		waitKey();
	}
}

void testNegativeImageFast()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		Mat src = imread(fname, IMREAD_GRAYSCALE);
		int height = src.rows;
		int width = src.cols;
		Mat dst = src.clone();

		double t = (double)getTickCount(); // Get the current time [s]

		// The fastest approach of accessing the pixels -> using pointers
		uchar *lpSrc = src.data;
		uchar *lpDst = dst.data;
		int w = (int) src.step; // no dword alignment is done !!!
		for (int i = 0; i<height; i++)
			for (int j = 0; j < width; j++) {
				uchar val = lpSrc[i*w + j];
				lpDst[i*w + j] = 255 - val;
			}

		// Get the current time again and compute the time difference [s]
		t = ((double)getTickCount() - t) / getTickFrequency();
		// Print (in the console window) the processing time in [ms] 
		printf("Time = %.3f [ms]\n", t * 1000);

		imshow("input image",src);
		imshow("negative image",dst);
		waitKey();
	}
}

void testColor2Gray()
{
	char fname[MAX_PATH];
	while(openFileDlg(fname))
	{
		Mat src = imread(fname);

		int height = src.rows;
		int width = src.cols;

		Mat dst = Mat(height,width,CV_8UC1);

		// Accessing individual pixels in a RGB 24 bits/pixel image
		// Inefficient way -> slow
		for (int i=0; i<height; i++)
		{
			for (int j=0; j<width; j++)
			{
				Vec3b v3 = src.at<Vec3b>(i,j);
				uchar b = v3[0];
				uchar g = v3[1];
				uchar r = v3[2];
				dst.at<uchar>(i,j) = (r+g+b)/3;
			}
		}
		
		imshow("input image",src);
		imshow("gray image",dst);
		waitKey();
	}
}

void testBGR2HSV()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		Mat src = imread(fname);
		int height = src.rows;
		int width = src.cols;

		// HSV components
		Mat H = Mat(height, width, CV_8UC1);
		Mat S = Mat(height, width, CV_8UC1);
		Mat V = Mat(height, width, CV_8UC1);

		// Defining pointers to each matrix (8 bits/pixels) of the individual components H, S, V 
		uchar* lpH = H.data;
		uchar* lpS = S.data;
		uchar* lpV = V.data;

		Mat hsvImg;
		cvtColor(src, hsvImg, COLOR_BGR2HSV);

		// Defining the pointer to the HSV image matrix (24 bits/pixel)
		uchar* hsvDataPtr = hsvImg.data;

		for (int i = 0; i<height; i++)
		{
			for (int j = 0; j<width; j++)
			{
				int hi = i*width * 3 + j * 3;
				int gi = i*width + j;

				lpH[gi] = hsvDataPtr[hi] * 510 / 360;	// lpH = 0 .. 255
				lpS[gi] = hsvDataPtr[hi + 1];			// lpS = 0 .. 255
				lpV[gi] = hsvDataPtr[hi + 2];			// lpV = 0 .. 255
			}
		}

		imshow("input image", src);
		imshow("H", H);
		imshow("S", S);
		imshow("V", V);

		waitKey();
	}
}

void testResize()
{
	char fname[MAX_PATH];
	while(openFileDlg(fname))
	{
		Mat src;
		src = imread(fname);
		Mat dst1,dst2;
		//without interpolation
		resizeImg(src,dst1,320,false);
		//with interpolation
		resizeImg(src,dst2,320,true);
		imshow("input image",src);
		imshow("resized image (without interpolation)",dst1);
		imshow("resized image (with interpolation)",dst2);
		waitKey();
	}
}

void testCanny()
{
	char fname[MAX_PATH];
	while(openFileDlg(fname))
	{
		Mat src,dst,gauss;
		src = imread(fname,IMREAD_GRAYSCALE);
		double k = 0.4;
		int pH = 50;
		int pL = (int) k*pH;
		GaussianBlur(src, gauss, Size(5, 5), 0.8, 0.8);
		Canny(gauss,dst,pL,pH,3);
		imshow("input image",src);
		imshow("canny",dst);
		waitKey();
	}
}

void testVideoSequence()
{
	_wchdir(projectPath);

	VideoCapture cap("Videos/rubic.avi"); // off-line video from file
	//VideoCapture cap(0);	// live video from web cam
	if (!cap.isOpened()) {
		printf("Cannot open video capture device.\n");
		waitKey(0);
		return;
	}
		
	Mat edges;
	Mat frame;
	char c;

	while (cap.read(frame))
	{
		Mat grayFrame;
		cvtColor(frame, grayFrame, COLOR_BGR2GRAY);
		Canny(grayFrame,edges,40,100,3);
		imshow("source", frame);
		imshow("gray", grayFrame);
		imshow("edges", edges);
		c = waitKey(100);  // waits 100ms and advances to the next frame
		if (c == 27) {
			// press ESC to exit
			printf("ESC pressed - capture finished\n"); 
			break;  //ESC pressed
		};
	}
}


void testSnap()
{
	_wchdir(projectPath);

	VideoCapture cap(0); // open the deafult camera (i.e. the built in web cam)
	if (!cap.isOpened()) // openenig the video device failed
	{
		printf("Cannot open video capture device.\n");
		return;
	}

	Mat frame;
	char numberStr[256];
	char fileName[256];
	
	// video resolution
	Size capS = Size((int)cap.get(CAP_PROP_FRAME_WIDTH),
		(int)cap.get(CAP_PROP_FRAME_HEIGHT));

	// Display window
	const char* WIN_SRC = "Src"; //window for the source frame
	namedWindow(WIN_SRC, WINDOW_AUTOSIZE);
	moveWindow(WIN_SRC, 0, 0);

	const char* WIN_DST = "Snapped"; //window for showing the snapped frame
	namedWindow(WIN_DST, WINDOW_AUTOSIZE);
	moveWindow(WIN_DST, capS.width + 10, 0);

	char c;
	int frameNum = -1;
	int frameCount = 0;

	for (;;)
	{
		cap >> frame; // get a new frame from camera
		if (frame.empty())
		{
			printf("End of the video file\n");
			break;
		}

		++frameNum;
		
		imshow(WIN_SRC, frame);

		c = waitKey(10);  // waits a key press to advance to the next frame
		if (c == 27) {
			// press ESC to exit
			printf("ESC pressed - capture finished");
			break;  //ESC pressed
		}
		if (c == 115){ //'s' pressed - snap the image to a file
			frameCount++;
			fileName[0] = NULL;
			sprintf(numberStr, "%d", frameCount);
			strcat(fileName, "Images/A");
			strcat(fileName, numberStr);
			strcat(fileName, ".bmp");
			bool bSuccess = imwrite(fileName, frame);
			if (!bSuccess) 
			{
				printf("Error writing the snapped image\n");
			}
			else
				imshow(WIN_DST, frame);
		}
	}

}

void make_grayscale(const Mat& img, Mat& gray) {

	int height = img.rows;
	int width = img.cols;

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			Vec3b v3 = img.at<Vec3b>(i, j);
			uchar b = v3[0];
			uchar g = v3[1];
			uchar r = v3[2];
			gray.at<uchar>(i, j) = (0.21 * r) + (0.71 * g) + (0.072 * b);
		}
	}
}

void make_binary_fixed(const Mat& img, Mat& binary) {

	int height = img.rows;
	int width = img.cols;

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			uchar val = img.at<uchar>(i, j);
			if (val > 50) {
				binary.at<uchar>(i, j) = 0;
			}
			else {
				binary.at<uchar>(i, j) = 255;
			}
		}
	}
}

int* calcHist(Mat src, int size) {

	int height = src.rows;
	int width = src.cols;

	int* h = (int*)calloc(256, sizeof(int));
	for (int i = 0; i < 256; i++) h[i] = 0;

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			uchar val = src.at<uchar>(i, j);
			h[val] += 1;
		}
	}

	return h;
}

void make_binary_adaptive(const Mat& src, Mat& binary) {

	int* hist = calcHist(src, 255);
	int min = 255;
	int max = 0;

	for (int i = 0; i < 255; i++) {
		if (hist[i] != 0 && i > max) {
			max = i;
		}
		if (hist[i] != 0 && i < min) {
			min = i;
		}
	}

	float T = (float)(min + max) / 2;

	float err = 0.1f;
	float T2 = 0;
	while (abs(T - T2) > err) {
		float x1 = 0;
		float x2 = 0;
		int n1 = 0;
		int n2 = 0;
		for (int i = min; i < T; i++) {
			x1 += i * hist[i];
			n1 += hist[i];
		}
		for (int i = T + 1; i <= max; i++) {
			x2 += i * hist[i];
			n2 += hist[i];
		}
		x1 /= n1;
		x2 /= n2;
		T2 = T;
		T = (x1 + x2) / 2;
	}

	for (int i = 0; i < src.rows; i++) {
		for (int j = 0; j < src.cols; j++) {
			if (src.at<uchar>(i, j) < T) {
				binary.at<uchar>(i, j) = 255;
			}
			else binary.at<uchar>(i, j) = 0;
		}
	}
}

void testMakeBinary()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{

		Mat src = imread(fname, IMREAD_GRAYSCALE);
		int height = src.rows;
		int width = src.cols;

		Mat binary_fixed = Mat(height, width, CV_8UC1);
		Mat binary_adaptive = Mat(height, width, CV_8UC1);

		make_binary_fixed(src, binary_fixed);
		make_binary_adaptive(src, binary_adaptive);

		imshow("input image", src);
		imshow("binary image fixed", binary_fixed);
		imshow("binary image adaptive", binary_adaptive);
		waitKey();
	}
}

void testMakeGreyscale()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{

		Mat src = imread(fname);
		int height = src.rows;
		int width = src.cols;

		Mat gray = Mat(height, width, CV_8UC1);

		make_grayscale(src, gray);

		imshow("input image", src);
		imshow("gray image", gray);
		waitKey();
	}
}

Mat createMatrix(char* type, int size)
{

	Mat matrix(size, size, CV_32FC1);
	int area = size * size;
	int i = 0;
	int j = 0;
	if (strcmp(type, "gauss") == 0) {
		matrix.at<float>(0, 0) = 1;
		matrix.at<float>(0, 1) = 2;
		matrix.at<float>(0, 2) = 1;
		matrix.at<float>(1, 0) = 2;
		matrix.at<float>(1, 1) = 4;
		matrix.at<float>(1, 2) = 2;
		matrix.at<float>(2, 0) = 1;
		matrix.at<float>(2, 1) = 2;
		matrix.at<float>(2, 2) = 1;
		return matrix;
	}
	if (strcmp(type, "sobel_x") == 0) {
		matrix.at<float>(0, 0) = -1;
		matrix.at<float>(0, 1) = 0;
		matrix.at<float>(0, 2) = 1;
		matrix.at<float>(1, 0) = -2;
		matrix.at<float>(1, 1) = 0;
		matrix.at<float>(1, 2) = 2;
		matrix.at<float>(2, 0) = -1;
		matrix.at<float>(2, 1) = 0;
		matrix.at<float>(2, 2) = 1;
		return matrix;
	}
	if (strcmp(type, "sobel_y") == 0) {
		matrix.at<float>(0, 0) = 1;
		matrix.at<float>(0, 1) = 2;
		matrix.at<float>(0, 2) = 1;
		matrix.at<float>(1, 0) = 0;
		matrix.at<float>(1, 1) = 0;
		matrix.at<float>(1, 2) = 0;
		matrix.at<float>(2, 0) = -1;
		matrix.at<float>(2, 1) = -2;
		matrix.at<float>(2, 2) = -1;
		return matrix;
	}
	return matrix;
}

Mat normalize(Mat src) {
	float min = 255.0;
	float max = 0.0;

	int height = src.rows;
	int width = src.cols;

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			if (src.at<float>(i, j) > max)
				max = src.at<float>(i, j);
			if (src.at<float>(i, j) < min)
				min = src.at<float>(i, j);
		}
	}

	Mat dst(src.rows, src.cols, CV_8UC1);

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			uchar norm = (255 * (src.at<float>(i, j) - min)) / (max - min);
			dst.at<uchar>(i, j) = norm;
		}
	}

	return dst;
}

void gaussianFilter(Mat& src, Mat& gauss)
{
	Mat matrix = createMatrix("gauss", 3);

	Mat dst(src.rows, src.cols, CV_32FC1);

	int height = src.rows;
	int width = src.cols;

	int matrixRows = matrix.rows;
	int matrixCols = matrix.cols;

	float sum = 0;

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			sum = 0;
			for (int k = 0; k < matrixRows; k++)
			{
				for (int l = 0; l < matrixCols; l++)
				{
					int pix_i = i + k - matrixRows / 2;
					int pix_j = j + l - matrixCols / 2;
					if (pix_i >= 0 && pix_i < height && pix_j >= 0 && pix_j < width) {
						sum += matrix.at<float>(k, l) * src.at<uchar>(pix_i, pix_j);
					}
				}
			}
			dst.at<float>(i, j) = sum;
		}
	}

	gauss = normalize(dst);
}

void sobel_gradient(const Mat& image, Mat& sobel_gradient) {
	Mat sobel_x = createMatrix("sobel_x", 3);
	Mat sobel_y = createMatrix("sobel_y", 3);

	Mat grad_x = Mat::zeros(image.size(), CV_32F);
	Mat grad_y = Mat::zeros(image.size(), CV_32F);

	for (int i = 1; i < image.rows - 1; ++i) {
		for (int j = 1; j < image.cols - 1; ++j) {
			float gx = 0, gy = 0;
			for (int m = -1; m <= 1; ++m) {
				for (int n = -1; n <= 1; ++n) {
					gx += image.at<uchar>(i + m, j + n) * sobel_x.at<float>(m + 1, n + 1);
					gy += image.at<uchar>(i + m, j + n) * sobel_y.at<float>(m + 1, n + 1);
				}
			}
			grad_x.at<float>(i, j) = gx;
			grad_y.at<float>(i, j) = gy;
		}
	}

	Mat gradient = grad_x - grad_y;
	gradient.convertTo(sobel_gradient, CV_8UC1);	
}

void dilate_fixed(const Mat& src, Mat& dst) {
	Mat struct_elem(21, 7, CV_8UC1, Scalar(255));
	for (int i = 0; i < 21; ++i) {
		struct_elem.at<uchar>(i, 3) = 0;
	}
	for (int j = 0; j < 7; ++j) {
		struct_elem.at<uchar>(10, j) = 0;
	}

	int height = src.rows;
	int width = src.cols;

	dst = Mat(height, width, CV_8UC1);

	for (int i = 0; i < src.rows; i++) {
		for (int j = 0; j < src.cols; j++) {
			if (src.at<uchar>(i, j) == 0) {
				for (int x = 0; x < struct_elem.rows; x++) {
					for (int y = 0; y < struct_elem.cols; y++) {
						if (struct_elem.at<uchar>(x, y) == 0) {
							int x_dil = i + x - struct_elem.rows / 2;
							int y_dil = j + y - struct_elem.cols / 2;
							if (x_dil >= 0 && x_dil < dst.rows && y_dil >= 0 && y_dil < dst.cols)
								dst.at<uchar>(x_dil, y_dil) = 0;
						}
					}
				}
			}
			else {
				dst.at<uchar>(i, j) = 255;
			}
		}
	}
}

void erode_fixed(const Mat& src, Mat& dst) {
	int height = src.rows;
	int width = src.cols;

	dst = Mat(height, width, CV_8UC1);

	Mat struct_elem(21, 7, CV_8UC1, Scalar(255));
	for (int i = 0; i < 21; ++i) {
		struct_elem.at<uchar>(i, 3) = 0;
	}
	for (int j = 0; j < 7; ++j) {
		struct_elem.at<uchar>(10, j) = 0;
	}

	for (int i = 0; i < src.rows; i++) {
		for (int j = 0; j < src.cols; j++) {
			bool match = true;
			for (int x = 0; x < struct_elem.rows && match; x++) {
				for (int y = 0; y < struct_elem.cols && match; y++) {
					int x_err = i + x - struct_elem.rows / 2;
					int y_err = j + y - struct_elem.cols / 2;
					if (x_err >= 0 && x_err < src.rows && y_err >= 0 && y_err < src.cols &&
						struct_elem.at<uchar>(x, y) == 0 && src.at<uchar>(x_err, y_err) != 0) {
						match = false;
					}
				}
			}
			if (match) {
				dst.at<uchar>(i, j) = 0;
			}
			else {
				dst.at<uchar>(i, j) = 255;
			}
		}
	}
}

void closure_fixed(Mat& src, Mat& dst) {
	Mat struct_elem(21, 7, CV_8UC1, Scalar(255));
	for (int i = 0; i < 21; ++i) {
		struct_elem.at<uchar>(i, 3) = 0;
	}
	for (int j = 0; j < 7; ++j) {
		struct_elem.at<uchar>(10, j) = 0;
	}

	int height = src.rows;
	int width = src.cols;

	Mat dilated = Mat(height, width, CV_8UC1);
	Mat eroded = Mat(height, width, CV_8UC1);

	// dilate
	for (int i = 0; i < src.rows; i++) {
		for (int j = 0; j < src.cols; j++) {
			if (src.at<uchar>(i, j) == 0) {
				for (int x = 0; x < 21; x++) {
					for (int y = 0; y < 7; y++) {
						if (struct_elem.at<uchar>(x, y) == 0) {
							int x_dil = i + x - 10;
							int y_dil = j + y - 3;
							if (x_dil >= 0 && x_dil < dilated.rows && y_dil >= 0 && y_dil < dilated.cols)
								dilated.at<uchar>(x_dil, y_dil) = 0;
						}
					}
				}
			}
		}
	}

	// erode
	for (int i = 0; i < dilated.rows; i++) {
		for (int j = 0; j < dilated.cols; j++) {
			bool match = true;
			for (int x = 0; x < 21 && match; x++) {
				for (int y = 0; y < 7 && match; y++) {
					int x_err = i + x - 10;
					int y_err = j + y - 3;
					if (x_err >= 0 && x_err < dilated.rows && y_err >= 0 && y_err < dilated.cols &&
						struct_elem.at<uchar>(x, y) == 0 && dilated.at<uchar>(x_err, y_err) != 0) {
						match = false;
					}
				}
			}
			if (match) {
				eroded.at<uchar>(i, j) = 0;
			}
			else {
				eroded.at<uchar>(i, j) = 255;
			}
		}
	}

	dst = eroded.clone();
}

bool compareRect(const Rect& a, const Rect& b) {
	return (a.width * a.height) > (b.width * b.height);
}

vector<Rect> components_bounding(const Mat& img, int k) {
	int di[] = { -1, -1, -1, 0, 0, 0, 1, 1, 1 };
	int dj[] = { -1, 0, 1, -1, 0, 1, -1, 0, 1 };

	float label = 0;

	Mat labels(img.rows, img.cols, CV_32SC1);
	labels.setTo(0);

	vector<Rect> bounding_boxes;

	auto isInside = [&](int x, int y) {
		return x >= 0 && x < img.cols && y >= 0 && y < img.rows;
		};

	for (int i = 0; i < img.rows; i++) {
		for (int j = 0; j < img.cols; j++) {
			if (img.at<uchar>(i, j) == 0 && labels.at<int>(i, j) == 0) {
				label++;
				std::queue<Point2i> queue;
				labels.at<int>(i, j) = label;
				queue.push({ j, i });

				int cmax = -1, cmin = img.cols, rmax = -1, rmin = img.rows;

				while (!queue.empty()) {
					Point2i p = queue.front(); queue.pop();
					for (int k = 0; k < 9; k++) {
						Point2i n(p.x + di[k], p.y + dj[k]);
						if (isInside(n.x, n.y)) {
							if (img.at<uchar>(n.y, n.x) == 0 && labels.at<int>(n.y, n.x) == 0) {

								labels.at<int>(n.y, n.x) = label;
								queue.push(n);

								if (n.x < cmin) cmin = n.x;
								if (n.x > cmax) cmax = n.x;
								if (n.y < rmin) rmin = n.y;
								if (n.y > rmax) rmax = n.y;
							}
						}
					}
				}

				bounding_boxes.push_back(Rect(cmin, rmin, cmax - cmin + 1, rmax - rmin + 1));
			}
		}
	}

	std::sort(bounding_boxes.begin(), bounding_boxes.end(), compareRect);
	if (k < bounding_boxes.size()) {
		bounding_boxes.erase(bounding_boxes.begin() + k, bounding_boxes.end());
	}

	return bounding_boxes;
}

void testSobel()
{
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		Mat src = imread(fname, IMREAD_GRAYSCALE);
		Mat sobel_gradient_mat;
		sobel_gradient(src, sobel_gradient_mat);
		
		imshow("Sobel Gradient", sobel_gradient_mat);
		waitKey();
	}
}

void testClosure() {
	char fname[MAX_PATH];
	while (openFileDlg(fname)) {
		Mat src = imread(fname, CV_8UC1);
		Mat dst = src.clone();

		closure_fixed(src, dst);

		imshow("SRC", src);
		imshow("CL", dst);
		waitKey();
	}
}

void testDilate() {
	char fname[MAX_PATH];
	while (openFileDlg(fname)) {
		Mat src = imread(fname, CV_8UC1);
		Mat dst = src.clone();

		dilate_fixed(src, dst);

		imshow("SRC", src);
		imshow("DIL", dst);
		waitKey();
	}
}

void testErode() {
	char fname[MAX_PATH];
	while (openFileDlg(fname)) {
		Mat src = imread(fname, CV_8UC1);
		Mat dst = src.clone();

		erode_fixed(src, dst);

		imshow("SRC", src);
		imshow("ERR", dst);
		waitKey();
	}
}

void testGaussianFilter() {
	char fname[MAX_PATH];
	while (openFileDlg(fname)) {
		Mat src = imread(fname, CV_8UC1);
		Mat dst = src.clone();

		gaussianFilter(src, dst);

		imshow("SRC", src);
		imshow("FLTR", dst);
		waitKey();
	}
}

void testConnectedComponents() {
	char fname[MAX_PATH];

	while (openFileDlg(fname))
	{
		int di[] = { -1, -1, -1, 0, 0, 0, 1, 1, 1 };
		int dj[] = { -1, 0, 1, -1, 0, 1, -1, 0, 1 };

		Mat src = imread(fname, CV_8UC1);
		components_bounding(src, 1);

		waitKey(0);
	}
}

void testAppShowSteps() {
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		Mat src;
		src = imread(fname);
		int height = src.rows;
		int width = src.cols;
		printf("Height: %d\nWidth: %d\n", height, width);
		imshow("Image", src);

		Mat gray = Mat(height, width, CV_8UC1);
		make_grayscale(src, gray);
		imshow("Gray Image", gray);
		
		Mat sobel_grad = Mat(height, width, CV_8UC1);
		sobel_gradient(gray, sobel_grad);
		imshow("Sobel Gradient", sobel_grad);

		Mat filtered_grad = Mat(height, width, CV_8UC1);
		gaussianFilter(sobel_grad, filtered_grad);
		imshow("Filtered Sobel Gradient", filtered_grad);

		Mat binary_filtr_grad = Mat(height, width, CV_8UC1);
		make_binary_adaptive(filtered_grad, binary_filtr_grad);
		imshow("Binary Filtered Sobel Gradient", binary_filtr_grad);

		Mat closed_binary_filtr_grad = Mat(height, width, CV_8UC1);
		closure_fixed(binary_filtr_grad, closed_binary_filtr_grad);
		imshow("Closed Binary Filtered Sobel Gradient", closed_binary_filtr_grad);

		Mat er1 = Mat(height, width, CV_8UC1);
		
		Mat dil1 = Mat(height, width, CV_8UC1);
		Mat dil2 = Mat(height, width, CV_8UC1);
		Mat dil3 = Mat(height, width, CV_8UC1);
		Mat dil4 = Mat(height, width, CV_8UC1);

		dilate_fixed(closed_binary_filtr_grad, dil1);
		dilate_fixed(dil1, dil2);
		dilate_fixed(dil2, dil3);
		dilate_fixed(dil3, dil4);
		erode_fixed(dil4, er1);
		imshow("Components Image", er1);

		vector<Rect> bounding_boxes = components_bounding(er1, 1);
		
		Mat final_img = src.clone();
		for (const auto& box : bounding_boxes) {
			rectangle(final_img, box, Scalar(0, 0, 255), 1);
		}
		imshow("Final Image", final_img);
		waitKey();
	}
}

void testAppNoShow() {
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		Mat src;
		src = imread(fname);
		int height = src.rows;
		int width = src.cols;
		printf("Height: %d\nWidth: %d\n", height, width);
		imshow("Image", src);

		Mat gray = Mat(height, width, CV_8UC1);
		make_grayscale(src, gray);

		Mat sobel_grad = Mat(height, width, CV_8UC1);
		sobel_gradient(gray, sobel_grad);

		Mat filtered_grad = Mat(height, width, CV_8UC1);
		gaussianFilter(sobel_grad, filtered_grad);

		Mat binary_filtr_grad = Mat(height, width, CV_8UC1);
		make_binary_adaptive(filtered_grad, binary_filtr_grad);

		Mat closed_binary_filtr_grad = Mat(height, width, CV_8UC1);
		closure_fixed(binary_filtr_grad, closed_binary_filtr_grad);

		Mat er1 = Mat(height, width, CV_8UC1);

		Mat dil1 = Mat(height, width, CV_8UC1);
		Mat dil2 = Mat(height, width, CV_8UC1);
		Mat dil3 = Mat(height, width, CV_8UC1);
		Mat dil4 = Mat(height, width, CV_8UC1);

		dilate_fixed(closed_binary_filtr_grad, dil1);
		dilate_fixed(dil1, dil2);
		dilate_fixed(dil2, dil3);
		dilate_fixed(dil3, dil4);
		erode_fixed(dil4, er1);

		vector<Rect> bounding_boxes = components_bounding(er1, 1);

		Mat final_img = src.clone();
		for (const auto& box : bounding_boxes) {
			rectangle(final_img, box, Scalar(0, 0, 255), 1);
		}
		imshow("Final Image", final_img);
		waitKey();
	}
}

void testApp() {
	int showbool = 0;
	std::cout << "Show steps (1/0) = ";
	cin >> showbool;
	
	if (showbool == 0) testAppNoShow();
	else testAppShowSteps();
}

void MyCallBackFunc(int event, int x, int y, int flags, void* param)
{
	//More examples: http://opencvexamples.blogspot.com/2014/01/detect-mouse-clicks-and-moves-on-image.html
	Mat* src = (Mat*)param;
	if (event == EVENT_LBUTTONDOWN)
		{
			printf("Pos(x,y): %d,%d  Color(RGB): %d,%d,%d\n",
				x, y,
				(int)(*src).at<Vec3b>(y, x)[2],
				(int)(*src).at<Vec3b>(y, x)[1],
				(int)(*src).at<Vec3b>(y, x)[0]);
		}
}

void testMouseClick()
{
	Mat src;
	// Read image from file 
	char fname[MAX_PATH];
	while (openFileDlg(fname))
	{
		src = imread(fname);
		//Create a window
		namedWindow("My Window", 1);

		//set the callback function for any mouse event
		setMouseCallback("My Window", MyCallBackFunc, &src);

		//show the image
		imshow("My Window", src);

		// Wait until user press some key
		waitKey(0);
	}
}

/* Histogram display function - display a histogram using bars (simlilar to L3 / Image Processing)
Input:
name - destination (output) window name
hist - pointer to the vector containing the histogram values
hist_cols - no. of bins (elements) in the histogram = histogram image width
hist_height - height of the histogram image
Call example:
showHistogram ("MyHist", hist_dir, 255, 200);
*/
void showHistogram(const std::string& name, int* hist, const int  hist_cols, const int hist_height)
{
	Mat imgHist(hist_height, hist_cols, CV_8UC3, CV_RGB(255, 255, 255)); // constructs a white image

	//computes histogram maximum
	int max_hist = 0;
	for (int i = 0; i<hist_cols; i++)
	if (hist[i] > max_hist)
		max_hist = hist[i];
	double scale = 1.0;
	scale = (double)hist_height / max_hist;
	int baseline = hist_height - 1;

	for (int x = 0; x < hist_cols; x++) {
		Point p1 = Point(x, baseline);
		Point p2 = Point(x, baseline - cvRound(hist[x] * scale));
		line(imgHist, p1, p2, CV_RGB(255, 0, 255)); // histogram bins colored in magenta
	}

	imshow(name, imgHist);
}

int main() 
{
	cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_FATAL);
    projectPath = _wgetcwd(0, 0);

	int op;
	do
	{
		system("cls");
		destroyAllWindows();
		printf("Menu:\n");
		printf(" 1 - Open image\n");
		printf(" 2 - Open BMP images from folder\n");
		printf(" 3 - Image negative\n");
		printf(" 4 - Image negative (fast)\n");
		printf(" 5 - BGR->Gray\n");
		printf(" 6 - BGR->Gray (fast, save result to disk) \n");
		printf(" 7 - BGR->HSV\n");
		printf(" 8 - Resize image\n");
		printf(" 9 - Canny edge detection\n");
		printf(" 10 - Edges in a video sequence\n");
		printf(" 11 - Snap frame from live video\n");
		printf(" 12 - Mouse callback demo\n");
		printf(" \n Project functions\n");
		printf(" 13 - Test App\n");
		printf(" 14 - Make Grayscale\n");
		printf(" 15 - Sobel Filtre\n");
		printf(" 16 - Make Binary\n");
		printf(" 17 - Closure\n");
		printf(" 18 - Gaussian Filter\n");
		printf(" 19 - Dilate\n");
		printf(" 20 - Erode\n");
		printf(" 21 - Connected Components\n");
		printf(" 0 - Exit\n\n");
		printf("Option: ");
		scanf("%d",&op);
		switch (op)
		{
			case 1:
				testOpenImage();
				break;
			case 2:
				testOpenImagesFld();
				break;
			case 3:
				testNegativeImage();
				break;
			case 4:
				testNegativeImageFast();
				break;
			case 5:
				testColor2Gray();
				break;
			case 6:
				testImageOpenAndSave();
				break;
			case 7:
				testBGR2HSV();
				break;
			case 8:
				testResize();
				break;
			case 9:
				testCanny();
				break;
			case 10:
				testVideoSequence();
				break;
			case 11:
				testSnap();
				break;
			case 12:
				testMouseClick();
				break;
			case 13:
				testApp();
			case 14:
				testMakeGreyscale();
				break;
			case 15:
				testSobel();
				break;
			case 16:
				testMakeBinary();
				break;
			case 17:
				testClosure();
				break;
			case 18:
				testGaussianFilter();
				break;
			case 19:
				testDilate();
				break;
			case 20:
				testErode();
				break;
			case 21:
				testConnectedComponents();
				break;
		}
	}
	while (op!=0);
	return 0;
}
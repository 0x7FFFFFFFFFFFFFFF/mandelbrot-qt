#include "mainwindow.h"
#include <QPainter>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QResizeEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      centerX(-0.5),
      centerY(0.0),
      zoom(1.0),
      dragging(false),
      selecting(false)
{
    resize(800, 600);
    setWindowTitle("Mandelbrot Set - Scroll to zoom, Right-click to pan, Left-click+drag to select");
    image = QImage(width(), height(), QImage::Format_RGB32);
    renderMandelbrot();
}

MainWindow::~MainWindow() {}

int MainWindow::mandelbrotIterations(double cx, double cy, int maxIter) const
{
    double x = 0.0, y = 0.0;
    int iter = 0;

    while (x*x + y*y <= 4.0 && iter < maxIter) {
        double xtemp = x*x - y*y + cx;
        y = 2.0*x*y + cy;
        x = xtemp;
        iter++;
    }

    return iter;
}

void MainWindow::renderMandelbrot()
{
    int w = image.width();
    int h = image.height();
    int maxIter = 256;

    for (int py = 0; py < h; py++) {
        for (int px = 0; px < w; px++) {
            double x0 = centerX + (px - w/2.0) / (w/4.0) / zoom;
            double y0 = centerY + (py - h/2.0) / (h/4.0) / zoom;

            int iter = mandelbrotIterations(x0, y0, maxIter);

            // Color mapping
            if (iter == maxIter) {
                image.setPixel(px, py, qRgb(0, 0, 0));
            } else {
                int r = (iter * 9) % 256;
                int g = (iter * 5) % 256;
                int b = (iter * 13) % 256;
                image.setPixel(px, py, qRgb(r, g, b));
            }
        }
    }

    update();
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.drawImage(0, 0, image);

    // Draw selection rectangle
    if (selecting) {
        painter.setPen(QPen(Qt::white, 2, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        QRect selRect = QRect(selectionStart, selectionEnd).normalized();
        painter.drawRect(selRect);
    }
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    image = QImage(width(), height(), QImage::Format_RGB32);
    renderMandelbrot();
    QMainWindow::resizeEvent(event);
}

void MainWindow::wheelEvent(QWheelEvent *event)
{
    double zoomFactor = event->angleDelta().y() > 0 ? 1.2 : 0.8;
    zoom *= zoomFactor;
    renderMandelbrot();
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        selecting = true;
        selectionStart = event->pos();
        selectionEnd = event->pos();
    } else if (event->button() == Qt::RightButton) {
        dragging = true;
        lastMousePos = event->pos();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (selecting) {
        selectionEnd = event->pos();
        update();
    } else if (dragging) {
        QPoint delta = event->pos() - lastMousePos;
        centerX -= delta.x() / (width()/4.0) / zoom;
        centerY -= delta.y() / (height()/4.0) / zoom;
        lastMousePos = event->pos();
        renderMandelbrot();
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && selecting) {
        selecting = false;

        QRect selRect = QRect(selectionStart, selectionEnd).normalized();

        // Only zoom if the selection is large enough
        if (selRect.width() > 10 && selRect.height() > 10) {
            int w = width();
            int h = height();

            // Calculate the center of the selected rectangle in complex plane coordinates
            double rectCenterX = (selRect.left() + selRect.right()) / 2.0;
            double rectCenterY = (selRect.top() + selRect.bottom()) / 2.0;

            double newCenterX = centerX + (rectCenterX - w/2.0) / (w/4.0) / zoom;
            double newCenterY = centerY + (rectCenterY - h/2.0) / (h/4.0) / zoom;

            // Calculate zoom factor based on the smaller dimension to keep aspect ratio
            double zoomFactorX = (double)w / selRect.width();
            double zoomFactorY = (double)h / selRect.height();
            double zoomFactor = qMin(zoomFactorX, zoomFactorY);

            centerX = newCenterX;
            centerY = newCenterY;
            zoom *= zoomFactor;

            renderMandelbrot();
        }

        update();
    } else if (event->button() == Qt::RightButton) {
        dragging = false;
    }
}

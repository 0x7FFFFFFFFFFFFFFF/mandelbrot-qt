#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    int mandelbrotIterations(double cx, double cy, int maxIter) const;
    void renderMandelbrot();

    QImage image;
    double centerX;
    double centerY;
    double zoom;
    QPoint lastMousePos;
    bool dragging;
    bool selecting;
    QPoint selectionStart;
    QPoint selectionEnd;
};
#endif // MAINWINDOW_H

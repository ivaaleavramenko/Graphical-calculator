#ifndef GRAPHWIDGET_H
#define GRAPHWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QVector>
#include <QPointF>
#include <QString>
#include <QColor>
#include <QFile>
#include <QTextStream>
#include <QtMath>
#include <QDebug>
#include <QJSEngine>

struct DataPoint {
    double x;
    double y;
    QString label;
};

struct Annotation {
    QPointF position;
    QString text;
    QColor color;
};

struct SelectedPoint {
    QPointF position;
    QColor color;
    QString coordinates;
};

class GraphWidget : public QWidget
{
    Q_OBJECT

public:
    GraphWidget(QWidget *parent = nullptr);
    
    void plotFunction(const QString &function, const QColor &color = Qt::blue);
    void clearGraph();
    void addAnnotation(const QPointF &pos, const QString &text, const QColor &color = Qt::red);
    void loadDataFromFile(const QString &filename);
    void setBackgroundColor(const QColor &color);
    void setLineColor(const QColor &color);
    void setPointSize(int size);
    void setSelectionMode(bool enabled);
    
    QVector<DataPoint> getData() const { return dataPoints; }

signals:
    void pointSelected(double x, double y);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    double evaluateFunction(double x, const QString &function);
    QPointF graphToWidget(const QPointF &point) const;
    QPointF widgetToGraph(const QPointF &point) const;
    void drawGrid(QPainter &painter);
    void drawAxes(QPainter &painter);
    void drawCoordinateSystem(QPainter &painter);
    void drawAxisArrows(QPainter &painter, const QPointF &center);
    void drawFunction(QPainter &painter, const QVector<QPointF> &points, const QColor &color);
    void drawDataPoints(QPainter &painter);
    void drawAnnotations(QPainter &painter);
    void drawSelectedPoints(QPainter &painter);
    void findNearestPoint(const QPointF &graphPoint);

    QVector<QVector<QPointF>> functionPoints;
    QVector<QColor> functionColors;
    QVector<QString> functionExpressions;
    QVector<DataPoint> dataPoints;
    QVector<Annotation> annotations;
    QVector<SelectedPoint> selectedPoints;
    
    QColor backgroundColor;
    QColor currentLineColor;
    int pointSize;
    
    double scale;
    QPointF offset;
    QPoint lastMousePos;
    
    double xMin, xMax, yMin, yMax;
    bool autoRange;
    bool selectionMode;
    SelectedPoint nearestPoint;
};

#endif

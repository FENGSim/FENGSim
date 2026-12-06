#ifndef VTKWIDGET_H
#define VTKWIDGET_H

#include "QVTKOpenGLNativeWidget.h"

#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkDataSetReader.h>
#include <vtkDataSetMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h>

#include "IVtkTools_ShapePicker.hxx"
#include "IVtkOCC_Shape.hxx"
#include "IVtkTools_ShapeDataSource.hxx"
#include "IVtkTools_ShapeObject.hxx"

class VTKWidget : public QVTKOpenGLNativeWidget
{
private:
    vtkSmartPointer<vtkRenderer> renderer;
    vtkSmartPointer<IVtkTools_ShapePicker> aPicker;
public:
    VTKWidget();
    virtual void mouseMoveEvent(QMouseEvent*);
    void MouseMove(Qt::MouseButtons nFlags, const QPoint point);
};

#endif // VTKWIDGET_H

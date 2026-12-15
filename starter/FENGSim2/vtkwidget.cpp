#include "vtkwidget.h"
#include "vtkPolyDataMapper.h"
#include "TopoDS_Shape.hxx"
#include "BRepPrimAPI_MakeBox.hxx"

#include "vtkCamera.h"

VTKWidget::VTKWidget()
{
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> renderWindow =
        vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    this->setRenderWindow(renderWindow);

    renderer = vtkSmartPointer<vtkRenderer>::New();
    renderer->SetBackground(0.1, 0.2, 0.3);
    //renderer->GetActiveCamera()->SetParallelProjection(1);
    renderWindow->AddRenderer(renderer);

    aPicker = vtkSmartPointer<IVtkTools_ShapePicker>::New();
    aPicker->SetRenderer(renderer);
    aPicker->SetTolerance(2.0);

    TopoDS_Shape S(BRepPrimAPI_MakeBox(gp_Ax2(gp_Pnt(0,0,0),gp_Dir(0,0,1)),1,1,1).Shape());
    IVtkOCC_Shape::Handle aShapeImpl = new IVtkOCC_Shape(S);
    vtkSmartPointer<IVtkTools_ShapeDataSource> aDS = vtkSmartPointer<IVtkTools_ShapeDataSource>::New();
    aDS->SetShape(aShapeImpl);

    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(aDS->GetOutputPort());

    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(1.0, 0.8, 0.2);
    IVtkTools_ShapeObject::SetShapeSource(aDS, actor);

    renderer->AddActor(actor);
    renderer->ResetCamera();
    renderWindow->Render();
}

#include "QMouseEvent"

void VTKWidget::mouseMoveEvent(QMouseEvent* event)
{
    if ( event->buttons() == Qt::LeftButton )
    {
        QVTKOpenGLNativeWidget::mouseMoveEvent(event);

    }
    else if ( event->buttons() == Qt::RightButton )
    {
        QVTKOpenGLNativeWidget::mouseMoveEvent(event);
    }
    else if ( event->buttons() == Qt::MiddleButton )
    {
        QVTKOpenGLNativeWidget::mouseMoveEvent(event);
    }
    else
    {
        MouseMove(event->buttons(),event->pos());
        QVTKOpenGLNativeWidget::mouseMoveEvent(event);
    }
}



void VTKWidget::MouseMove( Qt::MouseButtons nFlags, const QPoint point )
{
    std::cout << "vtk Paral proj: " << renderer->GetActiveCamera()->GetParallelProjection() << std::endl;
    double x = point.x()*devicePixelRatioF();
    double y = point.y()*devicePixelRatioF();
    aPicker->SetSelectionMode(SM_Solid);
    aPicker->SetTolerance(1);
    //aPicker->SetSelectionMode(SM_Face);
    aPicker->Pick(x,y,0.0,renderer);
    IVtk_ShapeIdList ids = aPicker->GetPickedShapesIds();
    std::cout << x << " " << y << " " << ids.Size() << std::endl;
    for (IVtk_ShapeIdList::Iterator anIt (ids); anIt.More(); anIt.Next()) {
        std::cout << anIt.Value() << " " << std::endl;
    }

    //    vtkActorCollection* acts = renderer->GetActors();
    //    int num = acts->GetNumberOfItems();
    //    //std::cout << num << std::endl;


    //    acts->InitTraversal();
    //    for (int i = 0; i < num; ++i)
    //    {
    //        vtkActor* actor = acts->GetNextActor();
    //        bool IsSelected = false;
    //        for (IVtk_ShapeIdList::Iterator anIt (ids); anIt.More(); anIt.Next())
    //        {
    //            if (actor->GetId() == anIt.Value())
    //            {
    //                IsSelected = true;
    //                if (actor->IsSelected() == true)
    //                {
    //                    actor->GetProperty()->SetColor(actor->GetProperty()->GetColor());
    //                }
    //                else
    //                {
    //                    actor->GetProperty()->SetColor(COLOR5);
    //                }
    //            }
    //        }
    //        if (IsSelected == false)
    //        {
    //            if (actor->IsSelected() == true)
    //            {
    //                //actor->GetProperty()->SetColor(COLOR5);
    //                actor->GetProperty()->SetColor(actor->GetProperty()->GetColor());
    //            }
    //            else if (actor->IsSelected() == false)
    //            {
    //                //actor->GetProperty()->SetColor(actor->GetProperty()->GetColor());
    //                //actor->GetProperty()->SetColor(COLOR0);
    //                if (actor==meas_cloud_target_actor)
    //                    actor->GetProperty()->SetColor(0,0,255);
    //                else if (actor==meas_cloud_source_actor)
    //                    actor->GetProperty()->SetColor(255,0,0);
    //                else if (actor==meas_cloud_icp_actor)
    //                    actor->GetProperty()->SetColor(0,255,0);
    //                else
    //                    actor->GetProperty()->SetColor(COLOR0);
    //            }
    //        }
    //    }
    //    //actor_meas_selected_bnd->GetProperty()->SetColor(COLOR1);
    //    GetRenderWindow()->Render();
}


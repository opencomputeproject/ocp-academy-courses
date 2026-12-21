void bolt(Renderer& R,V p,V axis,float radius,Mat mat=Mat(metal,.47),int detail=1){
 R.rod(p,axis,radius,radius*.31f,mat,detail?14:8);
 R.rod(p+axis*radius*.18f,axis,radius*.51f,radius*.09f,Mat(rubber,.04),6);
 if(detail)R.rod(p-axis*.14f*radius,axis,radius*1.23f,radius*.17f,Mat(graph,.44),14);
}

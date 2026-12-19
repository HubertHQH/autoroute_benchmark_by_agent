int value(Result&r){
 int c=r.vias.size()*1060,prev=0;
 for(int i=1;i<r.path.size();i++){
 int s=r.path[i]-r.path[i-1];if(abs(s)>=S){prev=0;continue;}
 c+=(abs(s)==1||abs(s)==W?10:14)+(prev&&prev!=s?48:0);
 prev=s;}
 return r.path.empty()?100000000:c;
}
int main(int argc,char**argv){
 init();templates();tasks();id=edges.size();
 string prefix=argv[2];int best=id;
 vector<int> todo;
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n,todo.push_back(t);
 loadstate(argv[1]);
 for(int pass=0;pass<atoi(argv[3]);pass++){
   int via=0,score=0,miss=0,upd=0;
   shuffle(todo.begin(),todo.end(),rng);
   stable_sort(todo.begin(),todo.end(),[](int a,int b){return res[a].path.empty()>res[b].path.empty();});
   for(int t:todo){
     auto&r=res[t];
     if(!r.path.empty()&&(edges[t-1].length<0||pass>0&&value(r)<600))continue;
     remove_edge(t);Result alt;
     heur=pass%2?12:13;viafee=1060;bend=44;
     if(r.path.empty())heur=18;
     if(route(t,r.path.empty()?2000000:245000,0,alt)&&value(alt)<value(r)){
       r=move(alt);mask(r);upd++;
     }else if(r.path.empty())cerr<<clock()<<" failed "<<t<<" "<<net[t]<<endl;
     place(t);
   }
   for(int t:todo){
    auto&r=res[t];via+=r.vias.size();if(r.path.empty())miss++;else score+=value(r);
   }
   cerr<<clock()<<" pass "<<pass<<" miss "<<miss<<" via "<<via<<" score "<<score<<" improved "<<upd<<endl;
   dump(prefix+to_string(pass));
 }
}

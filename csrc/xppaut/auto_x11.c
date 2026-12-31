

int auto_thick(void);
int auto_thin(void);
#include "auto_x11.h"
#include "xpp_script.h"
#include "auto_nox.h"
#include "init_conds.h"
#ifndef PARAM_BOX
#define PARAM_BOX 1       /* the parameter box of find_user_name (as in auto_nox.c) */
#endif
#include "derived.h"
#include "diagram.h"
#include "ggets.h"
#include <stdlib.h> /* pyauto-xpp: was stdfix.h */
#include <string.h>
#include <stdio.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <X11/keysymdef.h>
#include "auto.bitmap"
#include "newhome.h"
#include "mykeydef.h"
#include "xpplim.h"
#include "autlim.h"
#include "math.h"
#include "rubber.h"
#include "menudrive.h"
#include "many_pops.h"
#include "color.h"
#include "integrate.h"
#include "browse.h"
#include "numerics.h"

#include "pop_list.h"
#include "auto_syms.h"
#include <sys/time.h>
void sptable_refresh_now(void);
void bound_diagram(double *xlo,double *xhi,double *ylo,double *yhi);
int check_plot_type(int flag2,int icp1,int icp2);
void auto_view_changed(void);
void auto_show_end(const char *what,const char *tryit);
void sptable_grab_moved(void);
void sptable_refresh(void);
void sptable_flush(void);
void sptable_close(void);


#define RUBBOX 0
#define RUBLINE 1

#define RIGHT 6
#define LEFT 2
#define ESC 27
#define TAB 10
#define BAD 0
#define FINE 13


#define STD_WID 460	  /* golden mean  */
#define STD_HGT 284
#define MAX_LEN_SBOX 25

#define xds(a) { XDrawString(display,w,gc,5,CURY_OFFb,a,strlen(a));return;}

#define SBW XSetWindowBorderWidth(display,w,1)

#define MAX_AUT_PER 10



#define MYMASK  (ButtonPressMask|KeyPressMask|ExposureMask|StructureNotifyMask	|LeaveWindowMask|EnterWindowMask| ButtonMotionMask)

#define SIMPMASK (ButtonPressMask | KeyPressMask|ExposureMask    |StructureNotifyMask)

void set_ivar();
void sleep();
void storeautopoint();
void redo_all_fun_tables();
extern Display *display;
extern int TrueColorFlag;
extern unsigned int MyBackColor,MyForeColor,MyMainWinColor,MyDrawWinColor;
int AutoRedrawFlag=1;

extern int screen,storind,NODE;
extern GC gc, small_gc;
extern int DCURX,DCURXs,DCURY,DCURYs,CURY_OFFs,CURY_OFFb,CURY_OFF;
int STD_HGT_var =0;
int STD_WID_var =0;
int Auto_extra_wid,Auto_extra_hgt;
int Auto_x0,Auto_y0;
extern int load_all_labeled_orbits;
/* stuff for marking a branch  */
int mark_flag=0;
int mark_ibrs,mark_ibre;
int mark_ipts,mark_ipte;
int mark_ixs,mark_ixe,mark_iys,mark_iye;
extern Window command_pop;

extern double TEND;
extern int AutoTwoParam;
extern int NAutoPar;
extern int Auto_index_to_array[8];
extern int AutoPar[8];

extern int xorfix;

extern int TipsFlag;
extern unsigned int MyBackColor,MyForeColor,MyMainWinColor,MyDrawWinColor,GrFore,GrBack;

extern char *auto_hint[],*aaxes_hint[],*afile_hint[],*arun_hint[],*no_hint[],*aspecial_hint[];
double atof();

extern double constants[];

extern int DONT_XORCross;


AUTOWIN AutoW;


extern BIFUR Auto;


extern GRABPT grabpt;


extern DIAGRAM *bifd;
DIAGRAM *CUR_DIAGRAM;


extern int NBifs;


/* **************************************************** 
   Code here 
*****************************************************/

void ALINE(a,b,c,d)
     int a,b,c,d;
{
  XDrawLine(display,AutoW.canvas,small_gc,(a),(b),(c),(d));
}


void DLINE(a,b,c,d)
     double a,b,c,d; 
{
  ALINE(IXVal(a),IYVal(b),IXVal(c),IYVal(d));
}


void ATEXT(a,b,c) 
     int a,b;
     char *c;
{
  XDrawString(display,AutoW.canvas,small_gc,(a),(b),(c),strlen(c));
}



void clr_stab()
{
  int r=Auto.st_wid/4;
  XClearWindow(display,AutoW.stab);
  XDrawArc(display,AutoW.stab,small_gc,r,r,2*r,2*r,0,360*64);
}



void auto_stab_line(int x,int y,int xp, int yp)
{
   XDrawLine(display,AutoW.stab,small_gc,x,y,xp,yp);
}

void clear_auto_plot()
{
  XClearWindow(display,AutoW.canvas);
  redraw_auto_menus();
}


void redraw_auto_menus()
{
  display_auto(AutoW.axes);
  display_auto(AutoW.numerics);
  display_auto(AutoW.grab);
  display_auto(AutoW.run);
  display_auto(AutoW.redraw);
  display_auto(AutoW.clear);
  display_auto(AutoW.per);
  display_auto(AutoW.param);
  display_auto(AutoW.kill);
  display_auto(AutoW.file);
  display_auto(AutoW.abort);
}


int query_special(char* title,char *nsymb)
{
        int status=1;
        static char *m[]={"BP","EP","HB","LP",CYCLE_FOLD_SYM,"MX","PD","TR","UZ"};
	static  char key[]="behlcmptu";
	int ch=(char)auto_pop_up_list(title,m,key,9,11,1,10,10,
			     aspecial_hint,Auto.hinttxt);
	if(ch=='b'){
	  sprintf(nsymb,"BP");
	}
	else if(ch=='e'){
	  sprintf(nsymb,"EP");
	}
	else if(ch=='h'){
	   sprintf(nsymb,"HB");
	}
	else if(ch=='l'){ 
	   sprintf(nsymb,"LP");
	}
	else if(ch=='c'){ 
	   sprintf(nsymb,"%s",CYCLE_FOLD_SYM);
	}
	else if(ch=='m'){ 
	   sprintf(nsymb,"MX");
	}
	else if(ch=='p'){
	   sprintf(nsymb,"PD"); 
	}
	else if(ch=='t'){
	   sprintf(nsymb,"TR");  
	}
	else if(ch=='u'){ 
	   sprintf(nsymb,"UZ");
	}
	else
	{
	   status=0;   
	   sprintf(nsymb,"  ");
	}
	redraw_auto_menus();
	return(status);
}


void do_auto_range()
{
  double t=TEND;
  
  if(mark_flag==2)
    do_auto_range_go();
  TEND=t;
}

void  auto_get_info( int *n, char *pname )
{
  int i1,i2,ibr;
  DIAGRAM *d,*dnew;


  if(mark_flag==2){
    i1=abs(mark_ipts);
    ibr=mark_ibrs;
    i2=abs(mark_ipte);
    *n=abs(i2-i1);
    d=bifd;
    while(1){
      if(d->ibr==ibr && ((d->ntot==i1)||(d->ntot==(-i1))))
	{
	  strcpy(pname,upar_names[AutoPar[d->icp1]]);
	  break;
	}
       dnew=d->next;
       if(dnew==NULL){
	 
	 break;
       }
       d=dnew;
    }
  }
  
}
  
void auto_set_mark(int i)
{
  int pt,ibr;
  if(mark_flag==2){
    ibr=mark_ibrs;
    if(abs(mark_ipts)<abs(mark_ipte))
      pt=abs(mark_ipts)+i;
    else
      pt=abs(mark_ipte)+i;
    find_point(ibr,pt);
  }
}

void find_point(int ibr, int pt)
{
  int i;
  DIAGRAM *d,*dnew;
   if(NBifs<2)return;
   d=bifd;
   while(1)
     {
       if(d->ibr==ibr && ((d->ntot==pt)||(d->ntot==(-pt))))
	 {  /* need to look at both signs to ignore stability */
	   /* now we use this info to set parameters and init data */
	   for(i=0;i<NODE;i++)
	     set_ivar(i+1,d->u0[i]);
	   get_ic(0,d->u0);
	   for(i=0;i<NAutoPar;i++)
	     constants[Auto_index_to_array[i]]=d->par[i];
	   evaluate_derived();
	   redo_all_fun_tables();
	   redraw_params();
	   redraw_ics();
           if((d->per)>0)
	     set_total(d->per);		       
	   break;
	 }
       dnew=d->next;
       if(dnew==NULL){
	 
	 break;
       }
       d=dnew;
     }
}
        

/* What pressing Enter at the end of Grab mode does: make d the grabbed
   point -- fill in grabpt, set the parameters and initial conditions to the
   values at that point.  Shared by traverse_diagram() and auto_goto_point(). */
static void rec_grabbed(DIAGRAM *d);
void auto_grab_point(DIAGRAM *d)
{
  int i;
  grabpt.ibr=d->ibr;
  grabpt.lab=d->lab;
  for(i=0;i<8;i++)
    grabpt.par[i]=d->par[i];
  grabpt.icp1=d->icp1;
  grabpt.icp2=d->icp2;
  grabpt.per=d->per;
  grabpt.torper=d->torper;
  for(i=0;i<NODE;i++){
    grabpt.uhi[i]=d->uhi[i];
    grabpt.ulo[i]=d->ulo[i];
    grabpt.u0[i]=d->u0[i];
    grabpt.ubar[i]=d->ubar[i];
    set_ivar(i+1,grabpt.u0[i]);
  }
  get_ic(0,grabpt.u0);
  grabpt.flag=1;
  grabpt.itp=d->itp;
  grabpt.ntot=d->ntot;
  grabpt.nfpar=d->nfpar;
  grabpt.index=d->index;
  for(i=0;i<NAutoPar;i++)
    constants[Auto_index_to_array[i]]=grabpt.par[i];
  rec_grabbed(d);       /* File -> Record script */
}

/* ---- scripting: select a point of the bifurcation diagram, exactly as
   Grab mode followed by Enter would ------------------------------------
   kind  AG_TYPE   the n-th point of type symb (BP EP HB LP MX PD TR UZ);
                   n<0 counts from the end
         AG_LABEL  the point with AUTO label `label`
         AG_FIRST / AG_LAST   the first / last point
   branch !=0 restricts the search to that AUTO branch number (as shown by
   auto list; periodic branches are negative).
   Returns 0 on success; otherwise a message is left in err.              */
#define AG_TYPE 0
#define AG_LABEL 1
#define AG_FIRST 2
#define AG_LAST 3

/* "LP" is any limit point, a fold of equilibria or of cycles (it was before the two were told apart, and old scripts rely on it); the name
   of the fold of cycles finds only those; the other names are matched exactly */
static int sym_match(const char *have,const char *want)
{
  if(strcmp(have,want)==0)return 1;
  return strcmp(want,"LP")==0&&strcmp(have,CYCLE_FOLD_SYM)==0;
}

static int ag_matches(DIAGRAM *d,int kind,const char *symb,int label,int branch)
{
  char sy[3];
  if(branch!=0&&d->ibr!=branch)return 0;
  if(kind==AG_TYPE){get_diag_sym(sy,d->itp,d->ibr);return sym_match(sy,symb);}
  if(kind==AG_LABEL)return d->lab>0&&d->lab==label;
  return 1;
}

/* File -> Record script: write the grabbed point as an "auto goto" line --
   by its label if it has one, else as the n-th point of its type on its branch */
static void rec_grabbed(DIAGRAM *d)
{
  char sy[3];
  DIAGRAM *p;
  int nth=0;
  if(!script_recording())return;
  get_diag_sym(sy,d->itp,d->ibr);
  for(p=bifd;p!=NULL;p=p->next){
    if(ag_matches(p,AG_TYPE,sy,0,d->ibr))nth++;
    if(p==d)break;
  }
  rec_auto_goto(sy,d->lab,d->ibr,nth);
}

/* the same steps as Grab mode followed by FINE (Enter) in traverse_diagram() */
static void auto_grab_selected(DIAGRAM *sel)
{
  int ix,iy;
  clear_msg();
  mark_flag=0;
  DONT_XORCross=0;
  CUR_DIAGRAM=sel;
  traverse_out(sel,&ix,&iy,1);
  XORCross(ix,iy);
  DONT_XORCross=1;
  redraw_diagram();
  RedrawMark();
  auto_grab_point(sel);
  evaluate_derived();
  redo_all_fun_tables();
  redraw_params();
  redraw_ics();
  sptable_grab_moved();     /* the table of labelled points shows which one is grabbed */
}

int auto_goto_point(int kind,const char *symb,int n,int label,int branch,char *err,int errsize)
{
  DIAGRAM *d,*sel=NULL;
  int count=0,total=0;
  if(Auto.exist==0){
    snprintf(err,errsize,"the AUTO window is not open (open it with keys f a)");
    return 1;
  }
  if(NBifs<2||bifd==NULL){
    snprintf(err,errsize,"there is no AUTO diagram to navigate yet");
    return 1;
  }
  for(d=bifd;d!=NULL;d=d->next)
    if(ag_matches(d,kind,symb,label,branch))total++;
  if(total==0){
    if(kind==AG_TYPE)snprintf(err,errsize,"the diagram has no %s point%s",symb,branch!=0?" on that branch":"");
    else if(kind==AG_LABEL)snprintf(err,errsize,"the diagram has no point with label %d%s",label,branch!=0?" on that branch":"");
    else snprintf(err,errsize,"the diagram is empty");
    return 1;
  }
  if(kind==AG_FIRST)n=1;
  if(kind==AG_LAST)n=-1;
  if(kind==AG_LABEL&&n==0)n=1;
  if(n<0)n=total+n+1;
  if(n<1||n>total){
    snprintf(err,errsize,"the diagram has only %d %s point%s",total,kind==AG_TYPE?symb:"matching",total==1?"":"s");
    return 1;
  }
  for(d=bifd;d!=NULL;d=d->next){
    if(ag_matches(d,kind,symb,label,branch)){
      count++;
      if(count==n){sel=d;break;}
    }
  }
  if(sel==NULL){snprintf(err,errsize,"internal error: point not found");return 1;}
  auto_grab_selected(sel);
  return 0;
}

/* The slot (0, 1, ...) of an AUTO parameter, by the name that the Parameter button gives it; -1 if it is not one of them. */
int auto_par_slot(const char *name)
{
  int i,i1;
  if(name==NULL||name[0]==0)return -1;
  i1=find_user_name(PARAM_BOX,(char *)name);
  if(i1<0)return -1;
  for(i=0;i<NAutoPar;i++)if(AutoPar[i]==i1)return i;
  return -1;
}

/* auto goto <parameter>=<value>: the labelled point whose value of that parameter is the nearest to the value (on that branch, if one is given) */
int auto_goto_near(const char *par,double val,int branch,char *err,int errsize)
{
  DIAGRAM *d,*sel=NULL;
  double best=0.0,dist;
  int slot;
  if(Auto.exist==0){snprintf(err,errsize,"the AUTO window is not open");return 1;}
  if(NBifs<2||bifd==NULL){snprintf(err,errsize,"there is no AUTO diagram to navigate yet");return 1;}
  slot=auto_par_slot(par);
  if(slot<0){snprintf(err,errsize,"%s is not one of AUTO's parameters (see the Parameter button)",par);return 1;}
  for(d=bifd;d!=NULL;d=d->next){
    if(d->lab<=0)continue;
    if(branch!=0&&d->ibr!=branch)continue;
    dist=fabs(d->par[slot]-val);
    if(sel==NULL||dist<best){sel=d;best=dist;}
  }
  if(sel==NULL){snprintf(err,errsize,"the diagram has no labelled point%s",branch!=0?" on that branch":"");return 1;}
  auto_grab_selected(sel);
  return 0;
}

/* auto goto br B pt P: the point P of branch B (the numbers of the table, which do not change when a run is made shorter; periodic branches are
   negative, and the sign of the point number, which tells whether it is stable, does not matter) */
int auto_goto_brpt(int br,int pt,char *err,int errsize)
{
  DIAGRAM *d,*sel=NULL;
  if(Auto.exist==0){snprintf(err,errsize,"the AUTO window is not open");return 1;}
  if(NBifs<2||bifd==NULL){snprintf(err,errsize,"there is no AUTO diagram to navigate yet");return 1;}
  for(d=bifd;d!=NULL;d=d->next)
    if(d->ibr==br&&abs(d->ntot)==abs(pt)){sel=d;break;}
  if(sel==NULL){snprintf(err,errsize,"the diagram has no point %d on branch %d (see auto list; periodic branches are negative)",pt,br);return 1;}
  auto_grab_selected(sel);
  return 0;
}

/* A margin for a range: 5% of the span at each end; for a flat curve (no span to speak of) 0.1*max(|value|,1) on each side of it, so that a horizontal
   curve is not drawn along the edge of the plot. */
static void pad_range(double *lo,double *hi)
{
  double span=*hi-*lo,big,c,pad;
  big=(fabs(*lo)>fabs(*hi))?fabs(*lo):fabs(*hi);
  if(big<1.0)big=1.0;
  if(span<=1.e-9*big){
    c=0.5*(*lo+*hi);
    pad=0.1*((fabs(c)>1.0)?fabs(c):1.0);
    *lo=c-pad;
    *hi=c+pad;
  }
  else {
    pad=0.05*span;
    *lo-=pad;
    *hi+=pad;
  }
}

/* The limits of the points that are drawn in the present view (as bound_diagram, but it says how many there are). */
static int drawn_limits(double *xlo,double *xhi,double *ylo,double *yhi)
{
  DIAGRAM *d;
  double x,y1,y2,par1,par2;
  int n=0;
  *xlo=*ylo=1.e16;
  *xhi=*yhi=-1.e16;
  for(d=bifd;d!=NULL;d=d->next){
    if(!check_plot_type(d->flag2,d->icp1,d->icp2))continue;     /* only the points that are drawn in this view */
    par1=d->par[d->icp1];
    par2=0.0;
    if(d->icp2<NAutoPar)par2=d->par[d->icp2];
    auto_xy_plot(&x,&y1,&y2,par1,par2,d->per,d->uhi,d->ulo,d->ubar,d->norm);
    if(x<*xlo)*xlo=x;
    if(x>*xhi)*xhi=x;
    if(y2<*ylo)*ylo=y2;
    if(y1>*yhi)*yhi=y1;
    n++;
  }
  return n;
}

/* how many points of the diagram the present window would draw (the curves that this view has) */
int auto_count_drawn(void)
{
  double a,b,c,e;
  if(Auto.exist==0||bifd==NULL||bifd->next==NULL)return 0;
  return drawn_limits(&a,&b,&c,&e);
}

/* The vertical axis fitted to the diagram, with a margin (pad_range), and saved as the window of this view. */
void auto_fit_y_padded(void)
{
  double xlo,xhi,ylo,yhi;
  if(Auto.exist==0||bifd==NULL||bifd->next==NULL)return;
  if(drawn_limits(&xlo,&xhi,&ylo,&yhi)==0)return;
  pad_range(&ylo,&yhi);
  Auto.ymin=ylo;
  Auto.ymax=yhi;
  auto_view_changed();
  draw_bif_axes();
  redraw_diagram();
}

/* A window for the one-parameter (twopar=0) or two-parameter (twopar=1) view when nothing has been saved for it, or what was saved shows none of the
   curves: the parameters of the latest point of that kind, and both axes fitted to the points, with a margin.  Returns 0 if there is no such point. */
int auto_view_from_diagram(int twopar)
{
  DIAGRAM *d,*last=NULL;
  double xlo,xhi,ylo,yhi;
  if(Auto.exist==0||bifd==NULL||bifd->next==NULL)return 0;
  for(d=bifd;d!=NULL;d=d->next)
    if((d->flag2>0)==(twopar!=0))last=d;
  if(last==NULL)return 0;
  Auto.icp1=last->icp1;
  if(twopar){
    Auto.icp2=last->icp2;
    Auto.plot=4;                    /* Two par */
  }
  else if(Auto.plot==4)Auto.plot=2;  /* hi-lo */
  if(drawn_limits(&xlo,&xhi,&ylo,&yhi)==0)return 0;
  pad_range(&xlo,&xhi);
  pad_range(&ylo,&yhi);
  Auto.xmin=xlo;
  Auto.xmax=xhi;
  Auto.ymin=ylo;
  Auto.ymax=yhi;
  return 1;
}

/* ---- the labelled points of the diagram, for the Grab table (see codim2.c) ----
   A point is listed if AUTO gave it a label.  AUTO labels the special points and also every NPr-th point; the latter have no type, and are
   left out unless the filter is All. */
#define GT_NFILT 6
static const char *gt_filter_names[GT_NFILT]={"Special","Folds","Hopf","PD/TR","BP/EP","All"};

static int gt_pass(DIAGRAM *d,int filter)
{
  char sy[3];
  if(d->lab<=0)return 0;
  if(filter==5)return 1;
  get_diag_sym(sy,d->itp,d->ibr);
  if(sy[0]==' ')return 0;
  switch(filter){
  case 1: return strcmp(sy,"LP")==0||strcmp(sy,CYCLE_FOLD_SYM)==0;
  case 2: return strcmp(sy,"HB")==0;
  case 3: return strcmp(sy,"PD")==0||strcmp(sy,"TR")==0;
  case 4: return strcmp(sy,"BP")==0||strcmp(sy,"EP")==0;
  }
  return 1;
}

int auto_grab_nfilters(void){return GT_NFILT;}

const char *auto_grab_filter_name(int f)
{
  return gt_filter_names[((f%GT_NFILT)+GT_NFILT)%GT_NFILT];
}

int auto_grab_count(int filter)
{
  DIAGRAM *d;
  int n=0;
  if(Auto.exist==0)return 0;
  for(d=bifd;d!=NULL;d=d->next)if(gt_pass(d,filter))n++;
  return n;
}

static DIAGRAM *gt_kth(int filter,int k)
{
  DIAGRAM *d;
  int i=0;
  if(Auto.exist==0||k<0)return NULL;
  for(d=bifd;d!=NULL;d=d->next){
    if(!gt_pass(d,filter))continue;
    if(i==k)return d;
    i++;
  }
  return NULL;
}

/* The line for the k-th point (counting from 0) that passes the filter: branch, point, type, label, the parameters and the period.
   Returns 0 if there is no such point, 2 if it is the point that is current in the diagram (the grabbed one), 1 otherwise. */
int auto_grab_text(int filter,int k,char *buf,int len)
{
  DIAGRAM *d=gt_kth(filter,k);
  char sy[3];
  int n;
  if(d==NULL)return 0;
  get_diag_sym(sy,d->itp,d->ibr);
  n=snprintf(buf,len,"%4d %5d  %-4s %4d  %s=%.8g",d->ibr,d->ntot,sy,d->lab,upar_names[AutoPar[d->icp1]],d->par[d->icp1]);
  if(n>0&&n<len&&d->icp2<NAutoPar)
    n+=snprintf(buf+n,len-n,"  %s=%.8g",upar_names[AutoPar[d->icp2]],d->par[d->icp2]);
  /* the period is meaningful on a branch of periodic orbits (those have negative branch numbers) and at a Hopf point, the orbit that starts there; on a
     branch of equilibria the slot that holds it keeps whatever value it last had */
  if(n>0&&n<len&&d->per>0.0&&(d->ibr<0||(sy[0]=='H'&&sy[1]=='B')))
    snprintf(buf+n,len-n,"  T=%.6g",d->per);
  return (d==CUR_DIAGRAM)?2:1;
}

/* Grab the k-th point that passes the filter, as Grab and Enter would (see auto_goto_point). */
int auto_grab_kth(int filter,int k,char *err,int errsize)
{
  DIAGRAM *d=gt_kth(filter,k);
  if(d==NULL){snprintf(err,errsize,"there is no such point");return 1;}
  return auto_goto_point(AG_LABEL,"",1,d->lab,d->ibr,err,errsize);
}

/* print the labelled points of the diagram to the terminal */
void auto_list_points(void)
{
  DIAGRAM *d;
  char sy[3];
  int n=0;
  printf("  %4s %5s %-4s %5s   %s\n","br","pt","type","label","parameter");
  for(d=bifd;d!=NULL;d=d->next){
    if(d->lab==0)continue;
    get_diag_sym(sy,d->itp,d->ibr);
    printf("  %4d %5d %-4s %5d   %.10g\n",d->ibr,d->ntot,sy,d->lab,d->par[d->icp1]);
    n++;
  }
  if(n==0)printf("  (no labelled points)\n");
  fflush(stdout);
}

static void traverse_diagram_x(void);
/* Grab mode: the keys that move along the diagram are not recorded; the point
   that is chosen is (see auto_grab_point) */
void traverse_diagram()
{
  rec_auto_traverse_begin();
  traverse_diagram_x();
  rec_auto_traverse_end();
}

static void traverse_diagram_x()
{
  DIAGRAM *d,*dnew,*dold;
  int done=0;
  int ix,iy,i; 
  int lalo;
  XEvent ev;
  int kp;
  mark_flag=0;
  if(NBifs<2)return;
  
  d=bifd; 
  DONT_XORCross=0;
  traverse_out(d,&ix,&iy,1);
  
  while(done==0){
    xpp_next_event(&ev);
    if(ev.type==ButtonPress)
    {
  
  	int xm=ev.xmotion.x;
  	int ym=ev.xmotion.y;
	
	Window w=ev.xmotion.window;
  	
  	if(w==AutoW.canvas)
	{
       		clear_msg();
	        /*
		GO HOME
		*/
		XORCross(ix,iy);
		DONT_XORCross = 1;
		while (1){
        		dnew=d->prev;
        		if(dnew==NULL){dnew=d;break;}
        		/*bifd = dnew;*/
        		d=dnew;
		}
		d=dnew;
		CUR_DIAGRAM=d;
		traverse_out(d,&ix,&iy,0);
                /*
		END GO HOME
		*/
       
       		/*
		GO END
		*/
		int mindex=0;
		double dist;
		double ndist = Auto.wid*Auto.hgt;
		XORCross(ix,iy);
                lalo=load_all_labeled_orbits;
		load_all_labeled_orbits=0;
		while (1)
		{
			dist = sqrt(((double)(xm-ix))*((double)(xm-ix)) + ((double)(ym-iy))*((double)(ym-iy))); 
			if (dist<ndist)
			{
				ndist = dist;
				mindex=d->index;
			}
			dnew=d->next;
			if(dnew==NULL){dnew=d;break;}
			d=dnew;
			traverse_out(d,&ix,&iy,0);/*Need this each time to update the distance calc*/
	        }
		d=dnew;
       		CUR_DIAGRAM=d;
		load_all_labeled_orbits=lalo;
       		traverse_out(d,&ix,&iy,0);
		/*
		END GO END
		*/
		 
      
		
		/*
		GO HOME
		*/
		XORCross(ix,iy);
		while (1){
		        if (d->index == mindex){dnew=d;break;}
        		dnew=d->prev;
        		if(dnew==NULL){dnew=d;break;}
        		/*bifd = dnew;*/
        		d=dnew;
		}
		d=dnew;
		CUR_DIAGRAM=d;
		DONT_XORCross = 0;
		traverse_out(d,&ix,&iy,1);
                /*
		END GO HOME
		*/
		
	}
    }
    else if(ev.type==KeyPress){
        clear_msg();
	kp=get_key_press(&ev);
	char symb[3],nsymb[3];
        
	int found=0;

      switch(kp){
      case RIGHT:
	dnew=d->next;
	if(dnew==NULL)dnew=bifd;
	XORCross(ix,iy);
	d=dnew;
	CUR_DIAGRAM=dnew;
	traverse_out(d,&ix,&iy,1);
	break;
	
      case LEFT:
	dnew=d->prev;
	if(dnew==NULL)dnew=bifd;
	XORCross(ix,iy);
	d=dnew;
	CUR_DIAGRAM=dnew;
	traverse_out(d,&ix,&iy,1);
	break;
      case UP:
       if (!query_special("Next...",nsymb)){break;}
       XORCross(ix,iy);
       found=0;
       dold=d;
       while(1){
         dnew=d->next;
	 if(dnew==NULL){dnew=d;break;} 
	 get_diag_sym(symb,dnew->itp,dnew->ibr);
	 if(sym_match(symb,nsymb)){d=dnew;found=1;break;} 
         d=dnew;
         /*if(d->lab==0)break;*/
       }
       if (found)
       {
         d=dnew;
       }
       else
       {
         snprintf(Auto.hinttxt,255,"  Higher %s not found",nsymb);
	 display_auto(AutoW.hint);
	 d=dold;
       }
       CUR_DIAGRAM=d;
       traverse_out(d,&ix,&iy,1);
       break;
      case DOWN:
       if (!query_special("Previous...",nsymb)){break;}
       XORCross(ix,iy);
       found=0;
       dold=d;
       while(1){
         dnew=d->prev;
	 if(dnew==NULL){dnew=d;break;} 
	 get_diag_sym(symb,dnew->itp,dnew->ibr);
	 if(sym_match(symb,nsymb)){d=dnew;found=1;break;} 
         d=dnew;
       }
       if (found)
       {
         d=dnew;
       }
       else
       {
         snprintf(Auto.hinttxt,255,"  Lower %s not found",nsymb);
	 display_auto(AutoW.hint);
	 d=dold;
       }
       CUR_DIAGRAM=d;
       traverse_out(d,&ix,&iy,1);
       break; 
      case TAB:
       XORCross(ix,iy);
       while(1){
         dnew=d->next;
         if(dnew==NULL){dnew=bifd;break;} /*TAB wraps*/
         d=dnew;
         if(d->lab!=0)break;
       }
       d=dnew;
       CUR_DIAGRAM=d;
       traverse_out(d,&ix,&iy,1);
       break;
	/* New code */
      case 's': /* mark the start of a branch */
	if(mark_flag==0) {
	  MarkAuto(ix,iy);
	  mark_ibrs=d->ibr;
	  mark_ipts=d->ntot;
	  mark_flag=1;
	  mark_ixs=ix;
	  mark_iys=iy;

	}
	break;
      case 'e': /* mark end of branch */
	if(mark_flag==1){
	  MarkAuto(ix,iy);
	  mark_ibre=d->ibr;
	  mark_ipte=d->ntot;
	  mark_flag=2;
	  mark_ixe=ix;
	  mark_iye=iy;

	}
	break;
       case END:/*All the way to end*/
       XORCross(ix,iy);
       while (1){
               dnew=d->next;
               if(dnew==NULL){dnew=d;break;}
               /*bifd = dnew;*/
               d=dnew;
       }
       d=dnew;
       CUR_DIAGRAM=d;
       traverse_out(d,&ix,&iy,1);
       break;
       case HOME:/*All the way to beginning*/
       XORCross(ix,iy);
       while (1){
               dnew=d->prev;
               if(dnew==NULL){dnew=d;break;}
               /*bifd = dnew;*/
               d=dnew;
       }
       d=dnew;
       CUR_DIAGRAM=d;
       traverse_out(d,&ix,&iy,1);
       break;
       case PGUP: /*Same as TAB except we don't wrap*/
       XORCross(ix,iy);
       while(1){
         dnew=d->next;
         if(dnew==NULL){dnew=d;break;}
         d=dnew;
         if(d->lab!=0)break;
       }
       d=dnew;
       CUR_DIAGRAM=d;
       traverse_out(d,&ix,&iy,1);
       break;
       case PGDN: /*REVERSE TAB*/
       XORCross(ix,iy);
       while(1){
         dnew=d->prev;
         if(dnew==NULL){dnew=d;break;}
         d=dnew;
         if(d->lab!=0)break;
       }
       d=dnew;
       CUR_DIAGRAM=d;
       traverse_out(d,&ix,&iy,1);
       break;
      
      case FINE:
	done=1;
	XORCross(ix,iy);
	/*Cross should be erased now that we have made our selection.*/
	/*Seems XORing it with new draw can tend to bring it back randomly
	depending on the order of window expose events.  Best not
	to do the XORCross function at all.*/
	DONT_XORCross = 1;
	redraw_diagram();
	RedrawMark();
	break;
      case ESC:
	done=-1;
	break;
      }
    }
    
  }
  /*XORCross(ix,iy);
*/
  /* check mark_flag branch similarity */
  if(mark_flag==2){
    if(mark_ibrs!=mark_ibre)
      mark_flag=0;
  }
  if(done==1){
    auto_grab_point(d);
  }
  evaluate_derived();
  redo_all_fun_tables();
  redraw_params();
  redraw_ics();
}
    



void clear_auto_info()
{
 XClearWindow(display,AutoW.info);
}

void draw_auto_info(char *bob,int x,int y)
{
   XDrawString(display,AutoW.info,small_gc,x,y,bob,strlen(bob));
}

void refreshdisplay()
{
  XFlush(display);
}

/* Serve the events that are waiting, so that what was exposed is drawn and the ABORT button and Esc are seen.
   Before looking at the queue the server is asked to finish everything that was requested (XSync): what a request generates, such as
   the exposures of what a pop-up menu covered, or the repaint that follows a button being cleared for the highlight (XClearArea),
   arrives only after the server has dealt with it, and without this it can arrive after the last look at the queue; it then waits for
   the next call, which may be many seconds away when the steps of the continuation are slow, and the button stays blank until then.
   Serving an event can ask for more, so this goes on until nothing more comes. */
/* Cut a string so that it fits the width of a window, for the characters of the given width. */
static void auto_fit_text(Window w,int charw,char *s)
{
  XWindowAttributes wa;
  int maxc,l;
  if(!XGetWindowAttributes(display,w,&wa))return;
  maxc=(wa.width-16)/(charw>0?charw:6);
  l=(int)strlen(s);
  if(maxc>4&&l>maxc){s[maxc-3]='.';s[maxc-2]='.';s[maxc-1]='.';s[maxc]=0;}
}

/* The note at the end of a run (see auto_report_end in auto_nox.c): what happened in the third line of the information panel under the diagram, and
   what to try in the hint line under it, where the progress of the run was. */
void auto_show_end(const char *what,const char *tryit)
{
  char w1[320],w2[320];
  if(Auto.exist==0)return;
  snprintf(w1,sizeof(w1),"%s",what);
  snprintf(w2,sizeof(w2),"%s",tryit);
  auto_fit_text(AutoW.info,DCURXs,w1);
  auto_fit_text(AutoW.hint,DCURX,w2);
  XClearArea(display,AutoW.info,0,2*DCURYs+5,0,0,False);
  draw_auto_info(w1,10,3*DCURYs);
  snprintf(Auto.hinttxt,255,"%s",w2);
  display_auto(AutoW.hint);
  XFlush(display);
}

/* The progress line of a run: the step, the first parameter and the norm, in the hint line, a few times a second.  The note that says why the run
   ended (auto_report_end) takes its place when it is over. */
static void auto_progress(void)
{
  struct timeval tv;
  static double last=0.0;
  double now;
  char pn[16]="par";
  if(!AutoProgOn||Auto.exist==0)return;
  gettimeofday(&tv,NULL);
  now=(double)tv.tv_sec+1.e-6*(double)tv.tv_usec;
  if(now-last<0.25)return;
  last=now;
  if(Auto.icp1>=0&&Auto.icp1<NAutoPar)snprintf(pn,sizeof(pn),"%s",upar_names[AutoPar[Auto.icp1]]);
  snprintf(Auto.hinttxt,255,"Running: step %d   %s=%.5g   norm=%.4g   (ABORT or Esc stops it)",AutoProgStep,pn,AutoProgPar,AutoProgNorm);
  display_auto(AutoW.hint);
  XFlush(display);
}

int byeauto_(iflag)
     int *iflag;
{
  XEvent event;
  Window w;
  char ch;
  int busy,rounds=0;
  if(Auto.exist==0)return(1);
  *iflag=0;
  sptable_flush();
  auto_progress();
  do{
    busy=0;
    XSync(display,False);
    while(XPending(display)>0){
      busy=1;
      xpp_next_event(&event);
      switch(event.type){
      case Expose: do_expose(event);
        break;
      case ButtonPress:
        w=event.xbutton.window;
        if(w==AutoW.abort){SBW;*iflag=1;AutoAbortFlag=1;return(1);}
        break;
      case KeyPress:
        ch=get_key_press_nr(&event);    /* Esc during a run is not recorded */
        if(ch==ESC){*iflag=1;AutoAbortFlag=1;return(0);}
        break;
      }
    }
  }while(busy&&++rounds<20);
  return(0);
}

/* After a pop-up menu of the AUTO window has gone: draw what it covered now, before whatever the menu started (a run can go for a long
   time between two calls of byeauto_).  Only exposures and the highlight of the buttons are taken from the queue; the mouse and the
   keys are left for the main loop. */
static void auto_serve_exposures(void)
{
  XEvent ev;
  int busy,rounds=0;
  if(Auto.exist==0)return;
  do{
    busy=0;
    XSync(display,False);
    while(XCheckMaskEvent(display,ExposureMask|EnterWindowMask|LeaveWindowMask,&ev)){
      busy=1;
      if(ev.type==Expose)do_expose(ev);
      else wm_button_hover_event(&ev);
    }
  }while(busy&&++rounds<20);
}

void Circle(x,y,r)
     int x,y,r;
{
  XDrawArc(display,AutoW.canvas,small_gc,x-r,y-r,r<<1,r<<1,0,360*64);
}


void autocol(int col)
{
  set_scolor(col);

}


void autobw()
{
XSetBackground(display,small_gc,MyBackColor);
XSetForeground(display,small_gc,MyForeColor);
}


int auto_rubber(i1,j1,i2,j2,flag)
     int *i1,*i2,*j1,*j2,flag;
{
  return(rubber(i1,j1,i2,j2,AutoW.canvas,flag));
}

int auto_pop_up_list(title,list,key,n,max,def,x,y,hints,httxt)
int def,n,max,x,y;
char *title,**list,*key,**hints,*httxt;
{
  Window temp=AutoW.base;
  int ch=pop_up_list(&temp,title,list,key,n,max,def,x,y,hints,AutoW.hint,httxt);
  auto_serve_exposures();
  return ch;
}

void RedrawMark()
{
  if(mark_flag==2){
    MarkAuto(mark_ixs,mark_iys);
    MarkAuto(mark_ixe,mark_iye);
  }
}
void MarkAuto(x,y)
     int x,y;
{

  LineWidth(auto_thick());
  ALINE(x-8,y-8,x+8,y+8);
  ALINE(x+8,y-8,x-8,y+8);
  LineWidth(auto_thin());



}
void XORCross(x,y)
     int x,y;
{

   if (DONT_XORCross)
   {
	   return;
   }

   if(xorfix)
   {
	   XSetForeground(display,small_gc,MyDrawWinColor);
 	   XSetBackground(display,small_gc,MyForeColor);   
   }

     XSetFunction(display,small_gc,GXxor);
      LineWidth(auto_thick());
     ALINE(x-8,y,x+8,y);
     ALINE(x,y+8,x,y-8);
     XSetFunction(display,small_gc,GXcopy);
    LineWidth(auto_thin());
   if(xorfix)
   {
	   XSetForeground(display,small_gc,MyForeColor);   
 	   XSetBackground(display,small_gc,MyDrawWinColor);
   }
  
  XFlush(display);
}


void FillCircle(x,y,r)
     int x,y;
     int r;
{
  
    int  r2 = (int) (r / 1.41421356 + 0.5);
    int wh = 2 * r2;

    XFillArc(display, AutoW.canvas, small_gc, x - r2, y - r2, wh, wh, 0, 360*64);

}


void auto_update_view(float xlo,float xhi, float ylo, float yhi)
{
              Auto.xmin=xlo;
	      Auto.ymin=ylo;
	      Auto.xmax=xhi;
	      Auto.ymax=yhi;
	      redraw_diagram();

}
void auto_scroll_window()
{
  XEvent ev;
  int i=0,j=0;
  int i0=0,j0=0;
  int state=0;
  float x,y,x0,y0;
  float xlo=Auto.xmin;
  float ylo=Auto.ymin;
  float xhi=Auto.xmax;
  float yhi=Auto.ymax;
  float dx,dy;
  int alldone=0;
  /*    printf("xin: %g %g %g %g\n",xlo,xhi,ylo,yhi); */
  XSelectInput(display,AutoW.canvas,
   KeyPressMask|ButtonPressMask|ButtonReleaseMask|
		PointerMotionMask|ButtonMotionMask|ExposureMask);
  while(!alldone){
   xpp_next_event(&ev);
   switch(ev.type){
   case KeyPress:
     alldone=1;
     break;
   case Expose:
     do_expose(ev);
     break;
   case ButtonPress:
     if(state==0){
     i0=ev.xkey.x;
     j0=ev.xkey.y;

     /*  x0=Auto.xmin+(double)(i-Auto.x0)*(Auto.xmax-Auto.xmin)/(double)Auto.wid;
	 y0=Auto.ymin+(double)(Auto.y0-j+Auto.hgt)*(Auto.ymax-Auto.ymin)/(double)Auto.hgt;
	 printf("%d %d %g %g \n",i,j,x0,y0); */
        state=1;
    
     }
     break;
   case MotionNotify:
     if(state==1){
       i0=ev.xmotion.x;
       j0=ev.xmotion.y;
       dx=0.0;
       dy=0.0;
             auto_update_view(xlo+dx,xhi+dx,ylo+dy,yhi+dy);

       state=2;
       break;
     }
     if(state==2){
     i=ev.xmotion.x;
     j=ev.xmotion.y;
     /* x=Auto.xmin+(double)(i-Auto.x0)*(Auto.xmax-Auto.xmin)/(double)Auto.wid;
    y=Auto.ymin+(double)(Auto.y0-j+Auto.hgt)*(Auto.ymax-Auto.ymin)/(double)Auto.hgt;
    printf("%d %d %g %g \n",i,j,x,y,x0,y0);
     dx=-(x-x0)/2;
     dy=-(y-y0)/2; */
     dx=(float)(i0-i)*(Auto.xmax-Auto.xmin)/(float)Auto.wid;
     dy=(float)(j-j0)*(Auto.ymax-Auto.ymin)/(float)Auto.hgt;
     /*    printf("%d %d %d %d %g %g\n",i,j,i0,j0,dx,dy); */
      auto_update_view(xlo+dx,xhi+dx,ylo+dy,yhi+dy);
     
     }
     break;
   case ButtonRelease:
     state=0;
     xlo=xlo+dx;
     xhi=xhi+dx;
     ylo=ylo+dy;
     yhi=yhi+dy;
     break;

   }
  }
}




  

/* The widths used for the AUTO diagram: thick for the stable branches and the two-parameter curves, thin (half, rounded up) for the
   unstable branches, periodic orbits and labels.  The built-in values are 2 and 1. */
extern int AutoLineWidth;
int auto_thick(void)
{
  return AutoLineWidth;
}
int auto_thin(void)
{
  int w=(AutoLineWidth+1)/2;
  return (w<1)?1:w;
}

void LineWidth(wid)
     int wid;
{
 int ls=LineSolid;
 int cs=CapButt;
 int js=JoinRound;
 XSetLineAttributes(display,small_gc,wid,ls,cs,js);
}


void auto_motion(ev)
     XEvent ev;
{
  int i=ev.xmotion.x;
  int j=ev.xmotion.y;
  double x,y;
  Window w=ev.xmotion.window;
  if(Auto.exist==0)
    return;
  if(w==AutoW.canvas){
    x=Auto.xmin+(double)(i-Auto.x0)*(Auto.xmax-Auto.xmin)/(double)Auto.wid;
    y=Auto.ymin+(double)(Auto.y0-j+Auto.hgt)*(Auto.ymax-Auto.ymin)/(double)Auto.hgt;
    sprintf(Auto.hinttxt,"x=%g,y=%g",x,y);
    storeautopoint(x,y);
    display_auto(AutoW.hint);
  }
}

void display_auto(w)
Window w;
{
	
  int ix,iy;
  if(Auto.exist==0)return;
  if(w==AutoW.canvas){if(AutoRedrawFlag==1)redraw_diagram();};
  if(w==AutoW.stab)
  {
  	XFlush(display);
  	int r=Auto.st_wid/4;
  	XDrawArc(display,AutoW.stab,small_gc,r,r,2*r,2*r,0,360*64);
  	if (CUR_DIAGRAM != NULL)
	{
  		traverse_out(CUR_DIAGRAM,&ix,&iy,1);/*clr_stab();*/
	}
	XFlush(display);
  }
  if(w==AutoW.axes)xds("Axes");
  if(w==AutoW.numerics)xds("Numerics");
  if(w==AutoW.grab)xds("Grab");
  if(w==AutoW.run)xds("Run");
  if(w==AutoW.redraw)xds("reDraw");
  if(w==AutoW.clear)xds("Clear");
  if(w==AutoW.per)xds("Usr period");
  if(w==AutoW.kill)xds("Close");
  if(w==AutoW.param)xds("Parameter");
  if(w==AutoW.file)xds("File");
  if(w==AutoW.abort)xds("ABORT");
  if(w==AutoW.hint){
    XClearWindow(display,w);
    XDrawString(display,w,gc,8,CURY_OFF,Auto.hinttxt,strlen(Auto.hinttxt));
    return;
  }
}


Window lil_button(root,x,y,name)
     Window root;
     char *name;
     int x,y;
{
  Window win;
  /*int width=strlen(name)*DCURX+5;
  */
  int width=12*DCURX;
  win=make_button(root,x,y,width,DCURY+1,1);
  XSelectInput(display,win,MYMASK);
  return(win);
}
  
void aw()
{
  XFlush(display);
  sleep(5);
}
  

void make_auto(wname,iname)  /* this makes the auto window  */
     char *wname,*iname;

{
 int x,y,wid,hgt,addwid=16*DCURX,addhgt=3.0*DCURY,hinthgt=DCURY+6;
 Window base=0;
 int dely=DCURY+5;
 STD_HGT_var =20*DCURY;
 /*STD_WID_var =1.62*STD_HGT_var;*/
 STD_WID_var = 67*DCURX;
 int ymargin=4*DCURYs,xmargin=12*DCURXs;
 XTextProperty winname,iconname;
 XSizeHints size_hints;
 Auto_extra_wid=10+addwid;
 Auto_extra_hgt=addhgt+2*DCURY+hinthgt;
 wid=10+addwid+STD_WID_var+xmargin;
 hgt=addhgt+2*DCURY+STD_HGT_var+ymargin+hinthgt;
 x=addwid+5;
 y=DCURY;
 Auto_x0=x;
 Auto_y0=y;
 base=make_plain_window(RootWindow(display,screen),0,0,wid,hgt,4);
  XSetWindowBackground(display,base,MyMainWinColor);
 AutoW.base=base;

 strcpy(Auto.hinttxt,"hint");

 XSelectInput(display,base,ExposureMask|KeyPressMask|ButtonPressMask|
		StructureNotifyMask);

 XStringListToTextProperty(&wname,1,&winname);
 XStringListToTextProperty(&iname,1,&iconname);
  
 size_hints.flags=PPosition|PSize|PMinSize;
 size_hints.x=0;
 size_hints.y=0;
 size_hints.min_width=wid;
 size_hints.min_height=hgt;
 
 XClassHint class_hints;
 class_hints.res_name="";
 class_hints.res_class="";
 
 XSetWMProperties(display,base,&winname,&iconname,NULL,0,
		  &size_hints,NULL,&class_hints);

 make_icon((char*)auto_bits,auto_width,auto_height,base);

 AutoW.canvas=make_plain_window(base,x,y,STD_WID_var+xmargin,STD_HGT_var+ymargin,1);
 XSetWindowBackground(display,AutoW.canvas,MyDrawWinColor);
   XSelectInput(display,AutoW.canvas,MYMASK);


 x=DCURX;
 y=DCURY+STD_HGT_var+ymargin-8*DCURX;
 AutoW.stab=make_plain_window(base,x,y,12*DCURX,12*DCURX,2);
 Auto.st_wid=12*DCURX;
 x=DCURX+2;
 y=2*DCURY;
 Auto.hgt=STD_HGT_var;
 Auto.wid=STD_WID_var;
 Auto.x0=10*DCURXs;
 Auto.y0=2*DCURYs;
 AutoW.kill=lil_button(base,2,2,"Close");
 wm_register_close(base,AutoW.kill);
 AutoW.param=lil_button(base,x,y,"Parameter");
 y+=dely;
 AutoW.axes=lil_button(base,x,y,"Axes");
 y+=dely;
 AutoW.numerics=lil_button(base,x,y,"Numerics");
 y+=dely;
 AutoW.run=lil_button(base,x,y,"Run");
  y+=dely;
 AutoW.grab=lil_button(base,x,y,"Grab");
 y+=dely;
 AutoW.per=lil_button(base,x,y,"Usr Function");
 y+=dely;
 AutoW.clear=lil_button(base,x,y,"Clear");
 y+=dely;
 AutoW.redraw=lil_button(base,x,y,"reDraw");
 y+=dely;
 AutoW.file=lil_button(base,x,y,"File");

 y+=3*dely;
 AutoW.abort=lil_button(base,x,y,"ABORT");

 y=DCURY+STD_HGT_var+ymargin+5;
 x=addwid+5;
 AutoW.info=make_plain_window(base,x,y,STD_WID_var+xmargin,addhgt,2);
 AutoW.hint=make_plain_window(base,x,y+addhgt+6,STD_WID_var+xmargin,DCURY+2,2);
  
 draw_bif_axes(); 


}
 


void resize_auto_window(XEvent ev)
{

    int wid,hgt,addhgt=3.5*DCURY;
    STD_HGT_var =20*DCURY;
    /*STD_WID_var =1.62*STD_HGT_var;*/
    STD_WID_var = 50*DCURX;
    int ymargin=4*DCURYs,xmargin=12*DCURXs;
    if(ev.xconfigure.window==AutoW.base){
    wid=ev.xconfigure.width-Auto_extra_wid;
    hgt=ev.xconfigure.height-Auto_extra_hgt;
    
    addhgt=3.0*DCURY;
    
    XResizeWindow(display,AutoW.canvas,wid,hgt);
    Window root;
    int xloc;
    int yloc;
    unsigned int cwid;
    unsigned int chgt;
    unsigned int cbwid;
    unsigned int cdepth;
    
    XGetGeometry(display,AutoW.canvas,&root,&xloc,&yloc,&cwid,&chgt,&cbwid,&cdepth);

    Auto.hgt=chgt-ymargin;
    Auto.wid=cwid-xmargin;
    /*  printf("%l %d %d %d %d\n", AutoW.info,xloc,yloc+chgt+4,wid,addhgt);
	printf("%l %d %d %d %d\n", AutoW.hint,xloc,yloc+chgt+addhgt+10,wid,DCURY+2);  */
    /* XMoveWindow(display,AutoW.info,xloc,yloc+chgt+4); */
     if(TrueColorFlag>0){ 
     XMoveResizeWindow(display,AutoW.info,xloc,yloc+chgt+4,wid,addhgt);
         
     XMoveResizeWindow(display,AutoW.hint,xloc,yloc+chgt+addhgt+10,wid,DCURY+2);
      } 
    
    
    int ix,iy; 
    
    if(NBifs<2)return;
    traverse_out(CUR_DIAGRAM,&ix,&iy,1);
    
  }
}
    
    


void a_msg(i,v)
     int i;
     int v;
{
  if(v==0||TipsFlag==0)return;
  snprintf(Auto.hinttxt,255,auto_hint[i]);
  display_auto(AutoW.hint);
}

void clear_msg()
{
  Auto.hinttxt[0]='\0';
  display_auto(AutoW.hint);
}

/*  Auto event handlers   */


void auto_enter(w,v)
     Window w;
     int v;
{
  if(Auto.exist==0)return;
  if(w==AutoW.axes){XSetWindowBorderWidth(display,w,v); a_msg(1,v); return;}
  if(w==AutoW.numerics){ XSetWindowBorderWidth(display,w,v);a_msg(2,v);  return;}
  if(w==AutoW.grab){ XSetWindowBorderWidth(display,w,v); a_msg(4,v); return;}
  if(w==AutoW.run){ XSetWindowBorderWidth(display,w,v); a_msg(3,v); return;}
  if(w==AutoW.redraw){ XSetWindowBorderWidth(display,w,v);a_msg(7,v); return;}
  if(w==AutoW.clear){ XSetWindowBorderWidth(display,w,v); a_msg(6,v);return;}
  if(w==AutoW.per){ XSetWindowBorderWidth(display,w,v); a_msg(5,v); return;}
  if(w==AutoW.param){ XSetWindowBorderWidth(display,w,v);a_msg(0,v);return;}
   if(w==AutoW.kill){ XSetWindowBorderWidth(display,w,v);return;}
  if(w==AutoW.file){ XSetWindowBorderWidth(display,w,v); a_msg(8,v);return;}
}


void auto_button_x(XEvent ev);
/* the real work is in auto_button_x(); the wrapper only tells the recorder when
   the AUTO window is done with its popup menus */
void auto_button(ev)
     XEvent ev;
{
  auto_button_x(ev);
  rec_key_context(0);
}

void auto_button_x(ev)
     XEvent ev;
{
  Window w=ev.xbutton.window;
  if(Auto.exist==0)return;
  if(w==AutoW.axes){SBW;rec_auto_key('a');auto_plot_par(); return;}
  if(w==AutoW.numerics){SBW;rec_auto_key('n'); auto_num_par(); return;}
  if(w==AutoW.grab){SBW;rec_auto_key('g'); auto_grab(); return;}
  if(w==AutoW.run){SBW;rec_auto_key('r'); auto_run(); return;}
  if(w==AutoW.redraw){SBW;rec_auto_key('d'); redraw_diagram(); return;}
  if(w==AutoW.clear){SBW;rec_auto_key('c'); draw_bif_axes(); return;}
  if(w==AutoW.per){SBW;rec_auto_key('u'); auto_per_par(); return;}
  if(w==AutoW.param){SBW;rec_auto_key('p'); auto_params(); return;}
  if(w==AutoW.kill){SBW; auto_kill(); return;}
  if(w==AutoW.file){SBW;rec_auto_key('f');auto_file(); return;}
}


void auto_kill()
{
  Auto.exist=0;
  waitasec(ClickTime);
  sptable_close();
  XDestroySubwindows(display,AutoW.base);
  XDestroyWindow(display,AutoW.base);
  
}

/* window that receives scripted AUTO keys (0 if the AUTO window is not open) */
/* does a key press in window w belong to the AUTO window? (File -> Record script) */
int auto_owns_key(Window w)
{
  if(Auto.exist==0)return 0;
  return (w==AutoW.base||w==AutoW.canvas);
}

Window auto_key_window(void)
{
  if(Auto.exist==0)return 0;
  return AutoW.canvas;
}

void auto_keypress_x(XEvent ev,int *used);
void auto_keypress(ev,used)
     XEvent ev;
     int *used;
{
  auto_keypress_x(ev,used);
  rec_key_context(0);
}

void auto_keypress_x(ev,used)
     XEvent ev;
     int *used;
{
  Window w=ev.xkey.window;
 /* 
  int maxlen=64;
  char buf[65];
  XComposeStatus comp;
  KeySym ks;  */
  char ks;
  Window w2;
  int rev;
  
  *used=0;
  if(Auto.exist==0)return;
  XGetInputFocus(display,&w2,&rev);

 /* a key sent by a script (send_event) belongs to the window it was sent to; only a
    real keystroke follows the keyboard focus (XQuartz gives the focus to new windows) */
 if(w==AutoW.base||w==AutoW.canvas||(w2==AutoW.base&&!ev.xkey.send_event))
 {
   *used=1;
   rec_key_kind(2);                 /* recorded as autokeys (xpp_script.c) */
   ks=(char)get_key_press(&ev);
   /* XLookupString(&ev,buf,maxlen,&ks,&comp); */

   if(ks=='a'||ks=='A'){ auto_plot_par(); return;}
   if(ks=='n'||ks=='N'){ auto_num_par(); return;}
   if(ks=='G'||ks=='g'){ auto_grab(); return;}
   if(ks=='R'||ks=='r'){ auto_run(); return;}
   if(ks=='D'||ks=='d'){ redraw_diagram(); return;}
   if(ks=='C'||ks=='c'){ draw_bif_axes(); return;}
   if(ks=='U'||ks=='u'){ auto_per_par(); return;}
   if(ks=='P'||ks=='p'){ auto_params(); return;}
   if(ks=='F'||ks=='f'){ auto_file(); return;}

   
   if(ks==ESC){
			XSetInputFocus(display,command_pop,
				       RevertToParent,CurrentTime);
		   	return;
		      }
   

 }
  
}
 



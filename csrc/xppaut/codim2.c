/*
  codim2.c -- the table of codimension-two points found on two-parameter curves, and its window.

  The points come from codim2_stream() (hopf_l1.c) as the diagram is drawn; add_point() in auto_nox.c records each
  new one here.  Because the diagram is redrawn from its stored points, the table needs no other bookkeeping: a
  loaded diagram refills it, resetting the diagram empties it.

  Clicking a row
     * puts a horizontal and a vertical line through the point in the two-parameter diagram,
     * sets the two parameters of the curve to their values there, and the initial conditions to the
       equilibrium, so it can be looked at in the phase plane (the plot is redrawn, with the equilibrium marked).
*/
#include "codim2ui.h"
#include "ggets.h"
#include "graphics.h"
#include "init_conds.h"
#include "many_pops.h"
#include "menudrive.h"
#include "nullcline.h"
#include "pop_list.h"
#include "derived.h"
#include "tabular.h"
#include "diagram.h"
/* #include <stdlib.h> /* pyauto-xpp: was stdfix.h */
#include <math.h>
#include "struct.h"
#include "xpplim.h"
#include "parserslow.h"
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

extern Display *display;
extern int screen;
extern GC gc,small_gc;
extern int DCURXs,DCURYs,CURY_OFFs,DCURX,DCURY,CURY_OFF;
extern unsigned int MyBackColor,MyForeColor;
extern int NODE,NAutoPar,AutoPar[8];
extern char upar_names[MAXPAR][11];
extern char uvar_names[MAXODE][12];
extern double last_ic[MAXODE];
extern GRAPH *MyGraph;
extern Window draw_win;
extern int SCALEX;
extern int XPPBatch;
void wm_register_close(Window top,Window btn);
int auto_goto_point(int kind,const char *symb,int n,int label,int branch,char *err,int errsize);
void branch_end_clear(void);
void codim2_set_cross(double x,double y,int icp1,int icp2);
void codim2_hide_cross(void);
int codim2_cross_shown(void);

typedef struct {
  int type,kind,curve,icp1,icp2,nu;
  int oneparam,ibr,lab,nunst,nstab,rev;   /* the end of a branch of periodic orbits: its parameter and period */
  double per;
  char name1[12],name2[12],eig[72];
  double p1,p2,par[8];
  double *u;
} C2ROW;

static C2ROW *rows=NULL;
static int nrows=0,caprows=0,sel=-1,istart=0,autoopened=0;
static int gnote_sel=-1;      /* the note (a grey row of the Grab table) that was clicked last; any grab of a point takes the highlight away */

#define NVIS 14

static struct {
  int flag;
  Window base,list,close,expo,lines,up,down;
  int rowh,wid,hdr;
} cw;

static void draw_list(void);

/* interpolation leaves noise like 3e-15 where the value is really 0 */
static double c2_clean(double v){ return (fabs(v)<1.e-11)?0.0:v; }

int codim2_nrows(void){ return nrows; }

void codim2_clear(void)
{
  gnote_sel=-1;
  int i;
  for(i=0;i<nrows;i++)free(rows[i].u);
  free(rows);
  rows=NULL;
  nrows=caprows=0;
  sel=-1;
  istart=0;
  autoopened=0;
  branch_end_clear();
  codim2_cross_off();
  if(cw.flag)draw_list();
}

static void draw_toggle_label(Window w,char *s)
{
  XDrawString(display,w,small_gc,5,CURY_OFFs,s,strlen(s));
}

static void draw_list(void)
{
  int i,y,vis;
  char buf[200],a[60],b[60];
  if(!cw.flag)return;
  XClearWindow(display,cw.list);
  XSetForeground(display,small_gc,MyForeColor);
  sprintf(buf,"Type  %-24s%-24s%s","first parameter","second parameter","eigenvalues (smallest)");
  XDrawString(display,cw.list,small_gc,4,CURY_OFFs,buf,strlen(buf));
  XDrawLine(display,cw.list,small_gc,0,cw.rowh-1,cw.wid,cw.rowh-1);
  vis=nrows-istart;
  if(vis>NVIS)vis=NVIS;
  if(nrows==0){
    sprintf(buf,"(none found yet: run two-parameter fold or Hopf curves)");
    XDrawString(display,cw.list,small_gc,4,cw.rowh+CURY_OFFs,buf,strlen(buf));
    return;
  }
  for(i=0;i<vis;i++){
    C2ROW *r=&rows[istart+i];
    y=cw.rowh*(i+1);
    sprintf(a,"%s=%.7g",r->name1,c2_clean(r->p1));
    if(r->oneparam)sprintf(b,"T=%.6g",r->per);
    else sprintf(b,"%s=%.7g",r->name2,c2_clean(r->p2));
    sprintf(buf,"%-4s  %-24s%-24s%s",c2_names[r->type],a,b,r->eig);
    if(istart+i==sel){
      XSetForeground(display,small_gc,MyForeColor);
      XFillRectangle(display,cw.list,small_gc,0,y,cw.wid,cw.rowh);
      XSetForeground(display,small_gc,MyBackColor);
      XDrawString(display,cw.list,small_gc,4,y+CURY_OFFs,buf,strlen(buf));
      XSetForeground(display,small_gc,MyForeColor);
    }
    else
      XDrawString(display,cw.list,small_gc,4,y+CURY_OFFs,buf,strlen(buf));
  }
}

void codim2_open(void)
{
  int hgt,x=40,y=80,bh;
  XTextProperty winname,iconame;
  XSizeHints size_hints;
  char *name[]={"Codim-2 points"},*iname[]={"Codim2"};
  if(cw.flag){
    XRaiseWindow(display,cw.base);
    return;
  }
  hgt=DCURYs+4;
  cw.rowh=hgt;
  cw.wid=84*DCURXs;
  bh=hgt+8;
  cw.hdr=bh;
  /* to the right of the main window, where it does not cover AUTO's menu; pulled back if that is off the screen */
  x=SCALEX+30;
  if(x+cw.wid+2*DCURXs+20>DisplayWidth(display,screen))x=DisplayWidth(display,screen)-cw.wid-2*DCURXs-20;
  if(x<0)x=0;
  y=40;
  {
    int height=bh+(NVIS+1)*cw.rowh+4;
    cw.base=make_plain_window(RootWindow(display,screen),x,y,cw.wid+2*DCURXs+10,height,4);
    XStringListToTextProperty(name,1,&winname);
    XStringListToTextProperty(iname,1,&iconame);
    size_hints.flags=PPosition|PSize|PMinSize|PMaxSize;
    size_hints.x=x;
    size_hints.y=y;
    size_hints.width=cw.wid+2*DCURXs+10;
    size_hints.height=height;
    size_hints.min_width=size_hints.max_width=size_hints.width;
    size_hints.min_height=size_hints.max_height=height;
    XSetWMProperties(display,cw.base,&winname,&iconame,NULL,0,&size_hints,NULL,NULL);
    cw.close=make_button(cw.base,2,2,7*DCURXs,hgt,1);
    cw.expo=make_button(cw.base,2+8*DCURXs,2,8*DCURXs,hgt,1);
    cw.lines=make_button(cw.base,2+17*DCURXs,2,7*DCURXs,hgt,1);
    cw.up=make_window(cw.base,cw.wid+4,bh,2*DCURXs+4,hgt,1);
    cw.down=make_window(cw.base,cw.wid+4,bh+2*hgt,2*DCURXs+4,hgt,1);
    cw.list=make_plain_window(cw.base,0,bh,cw.wid,(NVIS+1)*cw.rowh,0);
    XSelectInput(display,cw.list,ExposureMask|ButtonPressMask);
    XSelectInput(display,cw.up,ExposureMask|ButtonPressMask|EnterWindowMask|LeaveWindowMask);
    XSelectInput(display,cw.down,ExposureMask|ButtonPressMask|EnterWindowMask|LeaveWindowMask);
    wm_register_close(cw.base,cw.close);
    cw.flag=1;
  }
}

void codim2_close(void)
{
  if(!cw.flag)return;
  codim2_hide_cross();     /* the lines belong to the point that is selected in the table; the point stays selected, and Lines brings them back */
  cw.flag=0;
  XDestroySubwindows(display,cw.base);
  XDestroyWindow(display,cw.base);
}


/* =====================================================================================================================
   The Grab table: the labelled points of the AUTO diagram (File, Grab table in the AUTO window).  Each row is a point of the diagram, with its branch,
   point number, type, label and parameters; click on one to grab it, as Grab followed by Enter would, whichever view of the diagram is on show,
   so that Run (Extend, Fixed Period, ...) goes on from it and the parameters and the initial conditions are those of the point.  The rows are read off the
   diagram when they are drawn, so the table is always the diagram's (it is not a copy).  The button on the right chooses which points are listed.
   ===================================================================================================================== */
static void codim2_goto(int k);
void sptable_refresh_now(void);
void sptable_refresh(void);
void sptable_grab_moved(void);
int auto_grab_nfilters(void);
const char *auto_grab_filter_name(int f);
int auto_grab_count(int filter);
int auto_grab_text(int filter,int k,char *buf,int len);
int auto_grab_kth(int filter,int k,char *err,int errsize);

static struct {
  int flag;
  Window base,list,close,expo,filt,up,down;
  int rowh,wid,hdr;
} gw;

/* The notes about the ends of branches of periodic orbits (SNIC, HOM? and LPO of the table of codim-2 points) are one-parameter notions: they
   cannot be followed in two parameters, so they are listed after the points of the diagram, in grey.  They are in Special and All.  Clicking
   one does what clicking it in the table of codim-2 points does. */
static int gt_wants_notes(int filter){return filter==0||filter==5;}

static int gt_nnotes(int filter)
{
  int i,n=0;
  if(!gt_wants_notes(filter))return 0;
  for(i=0;i<nrows;i++)if(rows[i].oneparam)n++;
  return n;
}

static int gt_note_row(int filter,int k)       /* the index in rows[] of the k-th note, or -1 */
{
  int i,n=0;
  if(!gt_wants_notes(filter)||k<0)return -1;
  for(i=0;i<nrows;i++){
    if(!rows[i].oneparam)continue;
    if(n==k)return i;
    n++;
  }
  return -1;
}

static int gt_total(int filter){return auto_grab_count(filter)+gt_nnotes(filter);}

/* the text of the k-th row; returns 0 if there is none, 2 for the row that is current, 1 otherwise, and *note is 1 for a note about the end of a branch */
static int gt_row_text(int filter,int k,char *buf,int len,int *note,int *rowidx)
{
  int n1=auto_grab_count(filter);
  *note=0;
  *rowidx=-1;
  if(k<n1)return auto_grab_text(filter,k,buf,len);
  {
    int ri=gt_note_row(filter,k-n1);
    C2ROW *r;
    char lab[12];
    if(ri<0)return 0;
    r=&rows[ri];
    if(r->lab>0)sprintf(lab,"%4d",r->lab);
    else strcpy(lab,"    ");
    snprintf(buf,len,"%4d %5s  %-4s %s  %s=%.8g  T=%.6g  (1-par)",r->ibr,"",c2_names[r->type],lab,r->name1,r->p1,r->per);
    *note=1;
    *rowidx=ri;
    return (ri==gnote_sel)?2:1;
  }
}

static int gstart=0,gfilter=0,gdirty=0;
static unsigned long ggrey=0;
static int ggrey_ok=0;
static double glast=0.0;

static double gnow(void)
{
  struct timeval tv;
  gettimeofday(&tv,NULL);
  return (double)tv.tv_sec+1.e-6*(double)tv.tv_usec;
}

static void gdraw_list(void)
{
  int n,vis,i,y;
  char buf[260];
  if(!gw.flag)return;
  XClearWindow(display,gw.list);
  XSetForeground(display,small_gc,MyForeColor);
  sprintf(buf,"%4s %5s  %-4s %4s  %s","Br","Pt","Ty","Lab","parameters");
  XDrawString(display,gw.list,small_gc,4,CURY_OFFs,buf,strlen(buf));
  XDrawLine(display,gw.list,small_gc,0,gw.rowh-1,gw.wid,gw.rowh-1);
  n=gt_total(gfilter);
  if(gstart>n-NVIS)gstart=n-NVIS;
  if(gstart<0)gstart=0;
  if(n==0){
    sprintf(buf,"(none yet: the diagram has no %s points)",auto_grab_filter_name(gfilter));
    XDrawString(display,gw.list,small_gc,4,gw.rowh+CURY_OFFs,buf,strlen(buf));
    return;
  }
  vis=n-gstart;
  if(vis>NVIS)vis=NVIS;
  for(i=0;i<vis;i++){
    int note,ri,r=gt_row_text(gfilter,gstart+i,buf,(int)sizeof(buf),&note,&ri);
    y=gw.rowh*(i+1);
    if(r==0)break;
    if(r==2){    /* the point that is grabbed */
      XSetForeground(display,small_gc,MyForeColor);
      XFillRectangle(display,gw.list,small_gc,0,y,gw.wid,gw.rowh);
      XSetForeground(display,small_gc,MyBackColor);
      XDrawString(display,gw.list,small_gc,4,y+CURY_OFFs,buf,strlen(buf));
      XSetForeground(display,small_gc,MyForeColor);
    }
    else {
      XSetForeground(display,small_gc,(note&&ggrey_ok)?ggrey:MyForeColor);   /* a note about the end of a branch is grey */
      XDrawString(display,gw.list,small_gc,4,y+CURY_OFFs,buf,strlen(buf));
      XSetForeground(display,small_gc,MyForeColor);
    }
  }
  sprintf(buf,"%d",n);
  XDrawString(display,gw.list,small_gc,gw.wid-(int)strlen(buf)*DCURXs-6,CURY_OFFs,buf,strlen(buf));
  XFlush(display);
}

/* a point has been grabbed, by a click in the table or by the keys of Grab mode: the note that was clicked last is no longer the current row */
void sptable_grab_moved(void)
{
  gnote_sel=-1;
  sptable_refresh_now();
}

/* redraw now (the grab has moved, the diagram has been redrawn or cleared) */
void sptable_refresh_now(void)
{
  if(!gw.flag)return;
  glast=gnow();
  gdirty=0;
  gdraw_list();
}

/* redraw, but not more than a few times a second: this is called for every labelled point that a run computes */
void sptable_refresh(void)
{
  if(!gw.flag)return;
  if(gnow()-glast<0.15){gdirty=1;return;}
  sptable_refresh_now();
}

/* called every time AUTO looks at the events: draw what the throttle held back */
void sptable_flush(void)
{
  if(gw.flag&&gdirty&&gnow()-glast>=0.15)sptable_refresh_now();
}

void sptable_close(void)
{
  if(!gw.flag)return;
  gw.flag=0;
  XDestroySubwindows(display,gw.base);
  XDestroyWindow(display,gw.base);
}

void sptable_open(void)
{
  int hgt,x,y,bh,height;
  XTextProperty winname,iconame;
  XSizeHints size_hints;
  char *name[]={"Grab table"},*iname[]={"Grab"};
  if(gw.flag){
    XRaiseWindow(display,gw.base);
    return;
  }
  hgt=DCURYs+4;
  gw.rowh=hgt;
  gw.wid=84*DCURXs;
  bh=hgt+8;
  gw.hdr=bh;
  x=SCALEX+30+3*DCURXs;
  if(x+gw.wid+2*DCURXs+20>DisplayWidth(display,screen))x=DisplayWidth(display,screen)-gw.wid-2*DCURXs-20;
  if(x<0)x=0;
  height=bh+(NVIS+1)*gw.rowh+4;
  /* below the table of codim-2 points, which opens by itself and would otherwise cover this one; on a screen that is too small for both, over it */
  y=40+height+30;
  if(y+height+10>DisplayHeight(display,screen))y=70;
  gw.base=make_plain_window(RootWindow(display,screen),x,y,gw.wid+2*DCURXs+10,height,4);
  XStringListToTextProperty(name,1,&winname);
  XStringListToTextProperty(iname,1,&iconame);
  size_hints.flags=PPosition|PSize|PMinSize|PMaxSize;
  size_hints.x=x;
  size_hints.y=y;
  size_hints.width=gw.wid+2*DCURXs+10;
  size_hints.height=height;
  size_hints.min_width=size_hints.max_width=size_hints.width;
  size_hints.min_height=size_hints.max_height=height;
  XSetWMProperties(display,gw.base,&winname,&iconame,NULL,0,&size_hints,NULL,NULL);
  gw.close=make_button(gw.base,2,2,7*DCURXs,hgt,1);
  gw.expo=make_button(gw.base,2+8*DCURXs,2,8*DCURXs,hgt,1);
  gw.filt=make_button(gw.base,2+17*DCURXs,2,14*DCURXs,hgt,1);
  gw.up=make_window(gw.base,gw.wid+4,bh,2*DCURXs+4,hgt,1);
  gw.down=make_window(gw.base,gw.wid+4,bh+2*hgt,2*DCURXs+4,hgt,1);
  gw.list=make_plain_window(gw.base,0,bh,gw.wid,(NVIS+1)*gw.rowh,0);
  XSelectInput(display,gw.list,ExposureMask|ButtonPressMask);
  XSelectInput(display,gw.up,ExposureMask|ButtonPressMask|EnterWindowMask|LeaveWindowMask);
  XSelectInput(display,gw.down,ExposureMask|ButtonPressMask|EnterWindowMask|LeaveWindowMask);
  wm_register_close(gw.base,gw.close);
  if(!ggrey_ok){
    XColor c,e;
    if(XAllocNamedColor(display,DefaultColormap(display,screen),"gray50",&c,&e)){ggrey=c.pixel;ggrey_ok=1;}
  }
  gw.flag=1;
  gstart=0;
  glast=0.0;
  XMapWindow(display,gw.base);
  XMapSubwindows(display,gw.base);
  gdraw_list();
}

static void gscroll(int d)
{
  int n=gt_total(gfilter),ni=gstart+d;
  if(ni>n-NVIS)ni=n-NVIS;
  if(ni<0)ni=0;
  if(ni!=gstart){gstart=ni;gdraw_list();}
}

static void gexport(void)
{
  char filename[256],buf[260];
  FILE *fp;
  int i,n=gt_total(gfilter),note,ri;
  if(n==0){err_msg("There are no points of this kind to write");return;}
  strcpy(filename,"points.dat");
  if(file_selector("Write the points of the table",filename,"*.dat")==0)return;
  fp=fopen(filename,"w");
  if(fp==NULL){err_msg("Can't open file");return;}
  fprintf(fp,"# %s points: branch point type label parameters\n",auto_grab_filter_name(gfilter));
  for(i=0;i<n;i++)
    if(gt_row_text(gfilter,i,buf,(int)sizeof(buf),&note,&ri))fprintf(fp,"%s\n",buf);
  fclose(fp);
}

/* the events of the table's windows; the first function says whether it was one of them */
static int gt_expose(Window w)
{
  if(!gw.flag)return 0;
  if(w==gw.list){gdraw_list();return 1;}
  if(w==gw.close){draw_toggle_label(w,"Close");return 1;}
  if(w==gw.expo){draw_toggle_label(w,"Export");return 1;}
  if(w==gw.filt){char lab[40];sprintf(lab,"Show:%s",auto_grab_filter_name(gfilter));draw_toggle_label(w,lab);return 1;}
  if(w==gw.up){XDrawString(display,w,small_gc,5,CURY_OFFs,"^",1);return 1;}
  if(w==gw.down){XDrawString(display,w,small_gc,5,CURY_OFFs,"v",1);return 1;}
  return 0;
}

static int gt_button(XEvent ev)
{
  Window w=ev.xbutton.window;
  if(!gw.flag)return 0;
  if(w==gw.close){sptable_close();return 1;}
  if(w==gw.expo){gexport();return 1;}
  if(w==gw.filt){
    gfilter=(gfilter+1)%auto_grab_nfilters();
    gstart=0;
    XClearWindow(display,gw.filt);
    {char lab[40];sprintf(lab,"Show:%s",auto_grab_filter_name(gfilter));draw_toggle_label(gw.filt,lab);}
    gdraw_list();
    return 1;
  }
  if(w==gw.up){gscroll(-NVIS+1);return 1;}
  if(w==gw.down){gscroll(NVIS-1);return 1;}
  if(w==gw.list){
    if(ev.xbutton.button==4){gscroll(-3);return 1;}
    if(ev.xbutton.button==5){gscroll(3);return 1;}
    {
      int r=ev.xbutton.y/gw.rowh-1;
      char err[200]="";
      int n1=auto_grab_count(gfilter);
      if(r>=0&&r<NVIS&&gstart+r<gt_total(gfilter)){
        if(gstart+r<n1){
          gnote_sel=-1;
          if(auto_grab_kth(gfilter,gstart+r,err,(int)sizeof(err))!=0)bottom_msg(2,err);
        }
        else {     /* a note about the end of a branch: the same as a click on it in the table of codim-2 points */
          int ri=gt_note_row(gfilter,gstart+r-n1);
          if(ri>=0){
            codim2_goto(ri);
            gnote_sel=ri;      /* (a grab inside codim2_goto cleared it) */
            sptable_refresh_now();
          }
        }
      }
    }
    return 1;
  }
  return 0;
}

static int gt_enter(Window w,int b)
{
  if(!gw.flag)return 0;
  if(w==gw.close||w==gw.expo||w==gw.filt||w==gw.up||w==gw.down){
    XSetWindowBorderWidth(display,w,b);
    return 1;
  }
  return 0;
}

void codim2_expose(Window w)
{
  if(gt_expose(w))return;
  if(!cw.flag)return;
  if(w==cw.list){draw_list();return;}
  if(w==cw.close){draw_toggle_label(w,"Close");return;}
  if(w==cw.expo){draw_toggle_label(w,"Export");return;}
  if(w==cw.lines){draw_toggle_label(w,"Lines");return;}
  if(w==cw.up){
    XDrawString(display,w,small_gc,5,CURY_OFFs,"^",1);
    return;
  }
  if(w==cw.down){
    XDrawString(display,w,small_gc,5,CURY_OFFs,"v",1);
    return;
  }
}

void codim2_enter(Window w,int b)
{
  if(gt_enter(w,b))return;
  if(!cw.flag)return;
  if(w==cw.close||w==cw.expo||w==cw.lines||w==cw.up||w==cw.down)
    XSetWindowBorderWidth(display,w,b);
}

/* ---- the table ---- */

int codim2_record(C2EVENT *ev,int icp1,int icp2,double tol1,double tol2)
{
  int i,n=NODE;
  double p1=ev->par[icp1],p2=(icp2<NAutoPar)?ev->par[icp2]:ev->par[icp1];
  C2ROW *r;
  for(i=0;i<nrows;i++){
    double d1,d2;
    if(rows[i].type!=ev->type||rows[i].icp1!=icp1||rows[i].icp2!=icp2)continue;
    d1=fabs(rows[i].p1-p1);
    d2=fabs(rows[i].p2-p2);
    /* the same point met again, because the diagram is redrawn: identical values */
    if(d1<=1.e-9*(1.0+fabs(p1))&&d2<=1.e-9*(1.0+fabs(p2)))return 0;
    /* The same codim-2 point is found again when two runs of the continuation cover the same stretch of curve
       (e.g. both ways from a fold, or a BT or zero-Hopf point that is on a fold curve and a Hopf curve): the
       positions then differ a little, by the interpolation error.  Points found on the SAME run are always
       different points, however close (generalized Hopf points can come in pairs near a BT). */
    if(rows[i].curve!=ev->curve&&d1<tol1&&d2<tol2)return 0;
  }
  if(nrows>=caprows){
    int nc=caprows?2*caprows:32;
    C2ROW *nr=(C2ROW *)realloc(rows,sizeof(C2ROW)*(size_t)nc);
    if(!nr)return 0;
    rows=nr;
    caprows=nc;
  }
  r=&rows[nrows];
  memset(r,0,sizeof(C2ROW));
  r->type=ev->type;
  r->kind=ev->kind;
  r->curve=ev->curve;
  r->icp1=icp1;
  r->icp2=icp2;
  r->p1=p1;
  r->p2=p2;
  for(i=0;i<8;i++)r->par[i]=ev->par[i];
  strncpy(r->name1,upar_names[AutoPar[icp1]],11);
  r->name1[11]=0;
  strncpy(r->name2,upar_names[AutoPar[(icp2<NAutoPar)?icp2:icp1]],11);
  r->name2[11]=0;
  r->nu=n;
  r->u=(double *)malloc(sizeof(double)*(size_t)(n>0?n:1));
  if(r->u)for(i=0;i<n;i++)r->u[i]=ev->u[i];
  codim2_eigs(ev->par,r->u?r->u:ev->u,r->eig,(int)sizeof(r->eig));
  nrows++;
  plintf("%s: %s = %.8g, %s = %.8g\n",c2_names[r->type],r->name1,c2_clean(r->p1),r->name2,c2_clean(r->p2));
  if(!autoopened&&!XPPBatch){
    autoopened=1;
    codim2_open();
  }
  if(cw.flag)draw_list();
  return 1;
}

/* a row was clicked */
static void codim2_goto(int k)
{
  C2ROW *r;
  int i;
  char msg[160];
  if(k<0||k>=nrows)return;
  sel=k;
  r=&rows[k];
  draw_list();
  sptable_refresh_now();

  if(r->oneparam&&r->type==C2_LPO){
    /* Grab the orbit (as Grab and Enter do; this also loads its parameters and state), so that Run offers Extend and Fixed Period.
       Fixed Period continues the orbit in two parameters with its period held fixed; for a large period this approximates the curve of
       SNIC or homoclinic orbits. */
    char err[200]="";
    if(auto_goto_point(1,"",1,r->lab,0,err,sizeof(err))==0)
      sprintf(msg,"LPO: the orbit of period %.5g (label %d) is grabbed; Run, Fixed Period continues it in two parameters",r->per,r->lab);
    else
      sprintf(msg,"LPO: %s",err);
    bottom_msg(2,msg);
    return;
  }

  /* the lines in the two-parameter diagram (not for the end of a branch of periodic orbits, which is a one-parameter notion) */
  if(!r->oneparam)codim2_set_cross(r->p1,r->p2,r->icp1,r->icp2);

  /* the parameters of the curve and the equilibrium, so that they can be looked at in the ODE/phase plane */
  /* every parameter AUTO was using, not only the two of the curve, so that the model is the one the curve was
     computed for (a slot that repeats an earlier parameter is skipped; the two of the curve are set last) */
  for(i=0;i<NAutoPar&&i<8;i++){
    int j,dup=0;
    for(j=0;j<i;j++)if(AutoPar[j]==AutoPar[i])dup=1;
    if(!dup)set_val(upar_names[AutoPar[i]],r->par[i]);
  }
  set_val(r->name1,r->p1);
  if(r->icp2!=r->icp1)set_val(r->name2,r->p2);
  if(r->u)for(i=0;i<r->nu&&i<NODE;i++)last_ic[i]=r->u[i];
  evaluate_derived();
  redo_all_fun_tables();
  redraw_params();
  redraw_ics();
  if(!XPPBatch){
    clr_all_scrns();
    redraw_dfield();
    create_new_cline();
    draw_label(draw_win);
    /* mark the equilibrium (only if the plot is a phase plane of two of the variables) */
    if(r->u&&!MyGraph->ThreeDFlag&&!MyGraph->TimeFlag&&
       MyGraph->xv[0]>=1&&MyGraph->xv[0]<=NODE&&MyGraph->yv[0]>=1&&MyGraph->yv[0]<=NODE)
      eq_symb(r->u,1);
  }
  if(r->oneparam&&r->type==C2_HOM)
    sprintf(msg,"HOM? at %s=%.6g (T=%.6g): the orbits are approaching a homoclinic orbit to the saddle shown   saddle eigenvalues: %s",r->name1,r->p1,r->per,r->eig);
  else if(r->oneparam)
    sprintf(msg,"%s at %s=%.6g (T=%.6g): %s",c2_names[r->type],r->name1,r->p1,r->per,r->eig);
  else
    sprintf(msg,"%s at %s=%.6g, %s=%.6g   eigenvalues: %s",c2_names[r->type],r->name1,r->p1,r->name2,r->p2,r->eig);
  bottom_msg(2,msg);
}

static void export_table(void)
{
  char filename[256];
  FILE *fp;
  int i,j;
  if(nrows==0){err_msg("There are no codim-2 points to write");return;}
  strcpy(filename,"codim2.dat");
  if(file_selector("Write codim-2 points",filename,"*.dat")==0)return;
  fp=fopen(filename,"w");
  if(fp==NULL){err_msg("Can't open file");return;}
  fprintf(fp,"# type  param1  value1  param2  value2  equilibrium (%d values)\n",NODE);
  for(i=0;i<nrows;i++){
    fprintf(fp,"%s %s %.12g %s %.12g",c2_names[rows[i].type],rows[i].name1,c2_clean(rows[i].p1),rows[i].name2,c2_clean(rows[i].p2));
    for(j=0;j<rows[i].nu;j++)fprintf(fp," %.12g",rows[i].u?rows[i].u[j]:0.0);
    fprintf(fp,"\n");
  }
  fclose(fp);
}

static void scroll(int d)
{
  int ni=istart+d;
  if(ni>nrows-NVIS)ni=nrows-NVIS;
  if(ni<0)ni=0;
  if(ni!=istart){istart=ni;draw_list();}
}

/* The Lines button: take away the two lines through the selected point in the two-parameter diagram, or bring them back. */
static void toggle_lines(void)
{
  if(codim2_cross_shown()){
    codim2_hide_cross();
    return;
  }
  if(sel>=0&&sel<nrows&&!rows[sel].oneparam)
    codim2_set_cross(rows[sel].p1,rows[sel].p2,rows[sel].icp1,rows[sel].icp2);
  else
    bottom_msg(2,"Click a point of the table first (the end of a branch of periodic orbits has no lines)");
}

void codim2_button(XEvent ev)
{
  Window w=ev.xbutton.window;
  if(gt_button(ev))return;
  if(!cw.flag)return;
  if(w==cw.close){codim2_close();return;}
  if(w==cw.expo){export_table();return;}
  if(w==cw.lines){toggle_lines();return;}
  if(w==cw.up){scroll(-NVIS+1);return;}
  if(w==cw.down){scroll(NVIS-1);return;}
  if(w==cw.list){
    if(ev.xbutton.button==4){scroll(-3);return;}
    if(ev.xbutton.button==5){scroll(3);return;}
    {
      int r=ev.xbutton.y/cw.rowh-1;
      if(r>=0&&r<NVIS&&istart+r<nrows)codim2_goto(istart+r);
    }
  }
}


/* The end of a branch of periodic orbits whose period is growing (see branchend.c): a SNIC, or a homoclinic orbit
   to a saddle.  The row has the parameter and the period, and in the last column what it is (or the saddle's
   eigenvalues). */
int codim2_record_end(int type,int icp1,const double *par,const double *u,int n,double per,
		      int ibr,int lab,int nu,int ns,int rev,const char *note)
{
  int i;
  C2ROW *r;
  for(i=0;i<nrows;i++)
    if(rows[i].oneparam&&rows[i].type==type&&rows[i].ibr==ibr&&rows[i].lab==lab)return 0;
  if(nrows>=caprows){
    int nc=caprows?2*caprows:32;
    C2ROW *nr=(C2ROW *)realloc(rows,sizeof(C2ROW)*(size_t)nc);
    if(!nr)return 0;
    rows=nr;
    caprows=nc;
  }
  r=&rows[nrows];
  memset(r,0,sizeof(C2ROW));
  r->type=type;
  r->oneparam=1;
  r->icp1=r->icp2=icp1;
  r->p1=par[icp1];
  r->p2=per;
  r->per=per;
  r->ibr=ibr;
  r->lab=lab;
  r->nunst=nu;
  r->nstab=ns;
  r->rev=rev;
  for(i=0;i<8;i++)r->par[i]=par[i];
  strncpy(r->name1,upar_names[AutoPar[icp1]],11);r->name1[11]=0;
  strcpy(r->name2,"T");
  r->nu=n;
  r->u=(double *)malloc(sizeof(double)*(size_t)(n>0?n:1));
  if(r->u)for(i=0;i<n;i++)r->u[i]=u[i];
  if(type==C2_HOM){
    double ev[1]={0};(void)ev;
    codim2_eigs(par,u,r->eig,(int)sizeof(r->eig));   /* the saddle's eigenvalues */
  }
  else {
    strncpy(r->eig,note,sizeof(r->eig)-1);r->eig[sizeof(r->eig)-1]=0;
  }
  nrows++;
  sptable_refresh();      /* the Grab table lists these too */
  if(!autoopened&&!XPPBatch){
    autoopened=1;
    codim2_open();
  }
  if(cw.flag)draw_list();
  return 1;
}

int auto_thick(void);
int auto_thin(void);
#include "branchend.h"
#include "codim2ui.h"
#include <string.h>
#include "parserslow.h"
#include "autevd.h"
#include "run_auto.h"
#include "auto_nox.h"
#include "auto_syms.h"
void auto_report_end(const char *dir);
void auto_show_end(const char *what,const char *tryit);
void sptable_refresh_now(void);
void sptable_grab_moved(void);
void sptable_open(void);
#include "auto_x11.h"
#include <libgen.h>
/* #include "f2c.h" */
#include "auto_f2c.h"
#include "auto_c.h"
#include "graf_par.h"

#include "load_eqn.h"

#include "read_dir.h"
#include "pp_shoot.h"

#include "read_dir.h"
/*#include "chunk.h"
*/

#include "kinescope.h"

#include "parserslow.h"
/*#include "graf_par.h"
*/
#include "ggets.h"

#include "init_conds.h"
#include "diagram.h"
#include "many_pops.h"
#include "browse.h"
#include "pop_list.h"



#include "menudrive.h"
#include <stdlib.h> /* pyauto-xpp: was stdfix.h */
#include <stdio.h>
#include <math.h>
#include <string.h>
#ifndef WCTYPE
#include <ctype.h>
#else
#include <wctype.h>
#endif

#include "axes2.h"
#include "graphics.h"

#include "xpplim.h"
#include "autlim.h"
#include "xAuto.h" 

#define MAXLINELENGTH 100000
#define PACK_AUTO 0
#define PACK_LBF 1
#define PARAM_BOX 1

#define RUBBOX 0
#define RUBLINE 1

/* #define RIGHT 6
   #define LEFT 2 */
#define ESC 27
#define TAB 10
#define BAD 0
#define FINE 13

#define UPT 6
#define SPT 7

#define OPEN_3 1
#define NO_OPEN_3 0
#define OVERWRITE 0
#define APPEND 1

/* calculation types */

int TypeOfCalc=0;
#define LPE2 1
#define LPP2 2
#define HB2 3
#define TR2 4
#define BR2 5
#define PD2 6
#define FP2 7
#define BV1 8
#define EQ1 9
#define PE1 10
#define DI1 11
#define HO2 12

#define STD_WID 460       /* golden mean  */
#define STD_HGT 284
#define MAX_LEN_SBOX 25
#define HI_P 0  /* uhi vs par */
#define NR_P 1  /* norm vs par */
#define HL_P 2  /* Hi and Lo vs par  periodic only */
#define PE_P 3  /* period vs par   */
#define P_P  4  /* param vs param  */

#define FR_P 10  /* freq vs par   */
#define AV_P 11 /* ubar vs par */
#define SPECIAL 5
#define SPER 3
#define UPER 4
#define CSEQ 1
#define CUEQ 2

#define DISCRETE 0
extern XAUTO xAuto;
extern int leng[MAXODE];
extern int PS_Color;
extern double TOR_PERIOD;
extern float **storage;
extern int storind;
extern double constants[];
extern int PointType;
extern int xorfix;
extern int NoBreakLine;
extern char *auto_hint[],*aaxes_hint[],*afile_hint[],*arun_hint[],*no_hint[];
extern int BVP_FLAG;

extern int fp8_is_open;
extern FILE *fp8;


/*extern char *strdup(const char *s);
*/

extern int AutoRedrawFlag;
extern int FLOWK;
extern int mark_flag;
extern int mark_ibrs,mark_ibre;
extern int mark_ipts,mark_ipte;
int SEc=20;
int UEc=0;
int SPc=26;
int UPc=28;
int HBc=0;
int LPc=20;
/*  two parameter colors  need to do this
    LP is 20 (red)
    HB  is  28 blue
    TR  is  26 (green) 
    PD  is 24  (orange)
    BR  is  27 (turquoise)
    FP  is 25  (olive)
*/

int LPP_color=0;
int LPE_color=20;
int HB_color=28;
int HB_sub_color=29;  /* two-parameter Hopf curve where the first Lyapunov coefficient is positive (subcritical): purple. Supercritical keeps HB_color */
int hopf_curve_point(int first,const double *par,const double *u,int icp1,int icp2,const char *name1,const char *name2,int *sign,double *frac);
int hopf_curve_sign(const double *par,const double *u,int icp1,int icp2);
int TR_color=26;
int PD_color=23;
int BR_color=27;
int FP_color=25;
int HO_color=29;

int RestartLabel=0;
/* 1 (the default): a run that starts a branch is made in both directions (see do_auto); the field Both dirs of the Numerics dialog, or @ bothdir=0 */
int AutoBothDir=1;
int auto_ntst=15,auto_nmx=200,auto_npr=50,auto_ncol=4;
/* the AUTO constants that only the second half of the Numerics dialog has; the defaults, and what the @ options set (IAD=, MXBF=, ...) */
int auto_iad=3,auto_mxbf=5,auto_iid=2,auto_itmx=8,auto_itnw=7,auto_nwtn=3,auto_iads=1;
double auto_ds=.02,  auto_dsmax=.5,  auto_dsmin=.001;
double auto_rl0=0.0,auto_rl1=2,auto_a0=0.0,auto_a1=1000.;
double  auto_xmax=2.5,  auto_xmin=-.5,auto_ymax=3.0,auto_ymin=-3.0;
double auto_epsl=1e-4,auto_epsu=1e-4,auto_epss=1e-4;
int auto_var=0;

int is_3_there=0;

int load_all_labeled_orbits=0;

int SuppressBP=0;
ROTCHK blrtn;
  


void evaluate_derived();
void redo_all_fun_tables();
void go_go_auto();
void extra();
void load_browser_with_branch();

GRABPT grabpt;

extern double MyData[MAXODE];
extern DIAGRAM *bifd;

extern int NBifs;
int AutoTwoParam=0;
int NAutoPar=8;
int Auto_index_to_array[8];
int AutoPar[8];


extern int TipsFlag;
extern unsigned int MyBackColor,MyForeColor,GrFore,GrBack;

void auto_scroll_window();
double atof();

/* the bounds of the second parameter in a two-parameter run, 0 and 0 for none (autevd.c) */
extern double AutoPar2Min,AutoPar2Max;
double outperiod[20];
integer UzrPar[20];
int NAutoUzr;

char *get_first();
char *get_next();

/*extern char this_file[100];*/
extern char this_file[XPP_MAX_NAME];

char this_auto_file[200];
char fort3[200];
char fort7[200];
char fort8[200];
char fort9[200];
char TMPSWAP[200];


extern char uvar_names[MAXODE][12];
extern char upar_names[MAXPAR][11];
extern int NUPAR;
unsigned int DONT_XORCross=0;

 
double XfromAuto,YfromAuto;
int FromAutoFlag=0;

extern int NODE,NEQ;
extern int METHOD;

int HomoFlag=0;
int sparity=0;
double homo_l[100],homo_r[100];
double HOMO_SHIFT=0.0;
extern char uvar_names[MAXODE][12];

extern int storind;
extern int DCURX,DCURXs,DCURY,DCURYs,CURY_OFFs,CURY_OFF;

BIFUR Auto;
ADVAUTO aauto;

int NewPeriodFlag;

AUTOAX Old1p;
AUTOAX Old2p;

/* color plot stuff */
void colset(int type )
{
  switch(type) {
  case CSEQ:
    autocol(SEc);
    break;
 case CUEQ:
    autocol(UEc);
    break;
 case SPER:
    autocol(SPc);
    break;
 case UPER:
    autocol(UPc);
    break;
  }
  
}

void pscolset2(int flag2)
{
   switch(flag2){
  case LPE2:
    set_linestyle(LPE_color-19);
    break;
  case LPP2:
    set_linestyle(LPP_color);
    break;
  case HB2:
    set_linestyle(HB_color-19);
    break;
  case TR2:
    set_linestyle(TR_color-19);
    break;
  case BR2:
    set_linestyle(BR_color-19);
    break;
  case PD2:
    set_linestyle(PD_color-19);
    break;
  case FP2:
     set_linestyle(FP_color-19);
    break;
  default:
    set_linestyle(0);
  }


}
void colset2(int flag2)
{
  LineWidth(auto_thick());
  switch(flag2){
  case LPE2:
    autocol(LPE_color);
    break;
  case LPP2:
    autocol(LPP_color);
    break;
  case HB2:
    autocol(HB_color);
    break;
  case TR2:
    autocol(TR_color);
    break;
  case BR2:
    autocol(BR_color);
    break;
  case PD2:
    autocol(PD_color);
    break;
  case FP2:
     autocol(FP_color);
    break;
  default:
    autocol(0);
  }


}

void storeautopoint(double x,double y)
{
  if(Auto.plot==P_P){
    XfromAuto=x;
    YfromAuto=y;
    FromAutoFlag=1;
  }
}
void setautopoint()
{
  if(FromAutoFlag)
    {
      FromAutoFlag=0;
      set_val(upar_names[AutoPar[Auto.icp1]],XfromAuto);
      set_val(upar_names[AutoPar[Auto.icp2]],YfromAuto);
      evaluate_derived();
      redo_all_fun_tables();
      redraw_params();
    }
}
      
void get_auto_str(xlabel,ylabel)
char *xlabel,*ylabel;
{
  
 sprintf(xlabel,"%s",upar_names[AutoPar[Auto.icp1]]);
 switch(Auto.plot){
 case HI_P:
 case HL_P:
   sprintf(ylabel,"%s",uvar_names[Auto.var]);
   break;
 case NR_P:
   sprintf(ylabel,"Norm");
   break;
 case PE_P:
   sprintf(ylabel,"Period");
   break;
 case FR_P:
   sprintf(ylabel,"Frequency");
   break;
 case P_P:
   sprintf(ylabel,"%s",upar_names[AutoPar[Auto.icp2]]);
   break;
 case AV_P:
   sprintf(ylabel,"%s_bar",uvar_names[Auto.var]);
   break;
 }
}

void draw_ps_axes()
{
 char sx[20],sy[20];
 set_scale(Auto.xmin,Auto.ymin,Auto.xmax,Auto.ymax);
 get_auto_str(sx,sy);
 Box_axis(Auto.xmin,Auto.xmax,Auto.ymin,Auto.ymax,sx,sy,0);
}

void draw_svg_axes()
{
 char sx[20],sy[20];
 set_scale(Auto.xmin,Auto.ymin,Auto.xmax,Auto.ymax);
 get_auto_str(sx,sy);
 Box_axis(Auto.xmin,Auto.xmax,Auto.ymin,Auto.ymax,sx,sy,0);
}

void draw_bif_axes()
{
 int x0=Auto.x0,y0=Auto.y0,ii,i0;
 int x1=x0+Auto.wid,y1=y0+Auto.hgt;
 char junk[20],xlabel[20],ylabel[20];
 clear_auto_plot();
 LineWidth(0);   /* the frame is always the thin line, whatever the curves use */
 ALINE(x0,y0,x1,y0);
 ALINE(x1,y0,x1,y1);
 ALINE(x1,y1,x0,y1);
 ALINE(x0,y1,x0,y0);
 sprintf(junk,"%g",Auto.xmin);
 ATEXT(x0,y1+DCURYs+2,junk);
 sprintf(junk,"%g",Auto.xmax);
 ii=strlen(junk)*DCURXs;
 ATEXT(x1-ii,y1+DCURYs+2,junk);
 sprintf(junk,"%g",Auto.ymin);
 ii=strlen(junk);
 i0=9-ii;
 if(i0<0)i0=0;
 ATEXT(i0*DCURXs,y1,junk);
 sprintf(junk,"%g",Auto.ymax);
 ii=strlen(junk);
 i0=9-ii;
 if(i0<0)i0=0;
 ATEXT(i0*DCURXs,y0+DCURYs,junk);
 get_auto_str(xlabel,ylabel);
 ATEXT((x0+x1)/2,y1+DCURYs+2,xlabel);
 ATEXT(10*DCURXs,DCURYs,ylabel);
 refreshdisplay();
}
   



int IXVal(x)
     double x;
{
  double temp=(double)Auto.wid*(x-Auto.xmin)/(Auto.xmax-Auto.xmin);
  return ((int) temp+Auto.x0);
}

int IYVal(y)
     double y;
{
  double temp=(double)Auto.hgt*(y-Auto.ymin)/(Auto.ymax-Auto.ymin);
  return(Auto.hgt-(int)temp+Auto.y0);
}

int chk_auto_bnds(int ix,int iy)
{
  int x1=Auto.x0,x2=Auto.x0+Auto.wid;
  int y1=Auto.y0,y2=Auto.y0+Auto.hgt;
  if((ix>=x1)&&(ix<x2)&&(iy>=y1)&&(iy<y2))return 1;
  return 0;
}
/*   File manipulation stuff  */
void renamef(old,new)
char *old,*new;
{
#ifdef _WIN32
 remove(new); /* rename() fails on Windows when the target exists */
#endif
 rename(old,new);
}

void cat_fp(fo)
     FILE *fo;
{
  int c;  
  rewind(fo);
  while((c=getc(fo))!=EOF){
     printf("%c",c);

 }
}
void cat_file(f)
     char *f;
{
  FILE *fo;
  int c;
  printf(" cat %s \n", f);
   fo=fopen(f,"r");
   while((c=getc(fo))!=EOF){
     printf("%c",c);

 }
   fclose(fo);
}

void copyf(old,new)
char *old,*new;
{
 FILE *fo,*fn;
 int c;
 fo=fopen(old,"r");
 fn=fopen(new,"w");
 

 while((c=getc(fo))!=EOF){
 	putc(c,fn);

 }
 fclose(fo);
 fclose(fn);
 
}

void appendf(old,new)
char *old,*new;
{
 FILE *fo,*fn;
 FILE *ft;
 int c;
 /*  printf("Appending old=%s new=%s\n",old,new); */
 fo=fopen(old,"r");
 if(fo==NULL)return; /* nothing to append (AUTO wrote no restart data) */
 fn=fopen(new,"r");
 if(fn==NULL){
     fclose(fo);

     copyf(old,new);
     return;
 }
 ft=fopen(TMPSWAP,"w");
 if(ft==NULL){
   printf("Can't open %s \n",TMPSWAP);
   return;
 }
 while((c=getc(fo))!= EOF)
 	putc(c,ft);
 fclose(fo);
 while((c=getc(fn))!=EOF)
       putc(c,ft);
 fclose(fn);
 fclose(ft);
 copyf(TMPSWAP,new);
 deletef(TMPSWAP);

}
void deletef(old)
     char *old;
{
    remove(old);

}



void close_auto(flg)  /* labels compatible with A2K  */
     int flg;
{
  char string[1000];
  /* fort.8 must be closed before it is renamed or appended: Windows cannot
     rename an open file, and POSIX would leave the open stream pointing at
     the renamed file */
  if(fp8_is_open){
    fclose(fp8);
    fp8_is_open=0;
  }
  if(flg==0) {/*Overwrite*/
    sprintf(string,"%s.b",this_auto_file);
    renamef(fort7,string);
    sprintf(string,"%s.d",this_auto_file);
    renamef(fort9,string);

    sprintf(string,"%s.s",this_auto_file);
    if(auto_append_s) /* new start, diagram kept: keep the earlier restart data */
      appendf(fort8,string);
    else
      renamef(fort8,string);
  }
  else {/*APPEND*/
    sprintf(string,"%s.b",this_auto_file);
    appendf(fort7,string);
    sprintf(string,"%s.d",this_auto_file); 
    appendf(fort9,string);  
    sprintf(string,"%s.s",this_auto_file);
    appendf(fort8,string);
  }

    deletef(fort8);

    fp8_is_open=0;
    deletef(fort7);
    deletef(fort9);
    deletef(fort3);

 
}

void create_auto_file_name()
{
  char string[200];
 char *basec,*bname,*dirc,*dname;

  basec = strdup(this_file);
  dirc  = strdup(this_file);
  bname = (char*)basename(basec);
  dname = (char*)dirname(dirc);
  
  char* HOME = getenv("HOME");

  if (HOME == NULL)
  {
  	HOME = dname;
  }
 
  sprintf(this_auto_file,"%s/%s",HOME,bname);

}
  
void open_auto(flg) /* compatible with new auto */
     int flg;
{
  char string[200];
  char *basec,*bname,*dirc,*dname;

  basec = strdup(this_file);
  dirc  = strdup(this_file);
  bname = (char*)basename(basec);
  dname = (char*)dirname(dirc);
  
  char* HOME = getenv("HOME");
  if (HOME == NULL)
  {
  	HOME = dname;
  }
 
  sprintf(this_auto_file,"%s/%s",HOME,bname);
  sprintf(fort3,"%s/%s",HOME,"fort.3");
  sprintf(fort7,"%s/%s",HOME,"fort.7");
  sprintf(fort8,"%s/%s",HOME,"fort.8");
  sprintf(fort9,"%s/%s",HOME,"fort.9");
  sprintf(TMPSWAP,"%s/%s",HOME,"__tmp__");
  is_3_there=flg;

  if(flg==1){
    sprintf(string,"%s.s",this_auto_file);
    copyf(string,fort3);
  }
  /* bname and dname pointed into these copies; they are not used again */
  free(basec);
  free(dirc);
}

/* MAIN Running routine  Assumes that Auto structure is set up */

extern int DelayFlag;
int dde_po_run(void);
int dde_po_hopf_run(void);
int dde_po_extend_run(void);
int dde_po_pd_run(void);
int dde_po_fold2_run(void);
int dde_po_pd2_run(void);
int dde_po_tr2_run(void);
int dde_po_get_orbit(int ibr,int lab,double per,int maxrows,int *nrow,double **ts,double **us);
extern int MAXSTOR;
/* If AUTO stopped with a parameter that is NaN or infinite, or far outside
   the Par min/max window (AUTO checks the window only after a step, so it
   can be overshot by about a step but not by more than the window itself),
   put back the values the model had before the run.  Otherwise the model is
   left at the last point, as it always was. */
static void restore_auto_params(int n,const double *saved)
{
  int i,bad=0;
  double lo=Auto.rl0,hi=Auto.rl1,w,x;
  if(lo>hi){x=lo;lo=hi;hi=x;}
  w=hi-lo;
  for(i=0;i<n;i++){
    x=constants[Auto_index_to_array[i]];
    if(!isfinite(x)){bad=1;break;}
    if(i==Auto.icp1&&(x<lo-w||x>hi+w)){bad=1;break;}
  }
  if(!bad)return;
  for(i=0;i<n;i++)
    constants[Auto_index_to_array[i]]=saved[i];
  evaluate_derived();
  redo_all_fun_tables();
  plintf("AUTO ended with a parameter outside its range or not finite: parameters restored to their values before the run\n");
}




/* ---------------------------------------------------------------------------------------------------------------------------------------------------
   The start of a steady-state run.  AUTO starts from the initial conditions of the main window and has only a few Newton iterations to reach the
   equilibrium (ITNW), so a state that is not close to one makes the run fail at the first step.  So, unless @ autoequil=0 says not, the starting state is
   refined first with the Newton solver of Sing pts (rooter).  The refined state is given to AUTO (stpnt in autpp.c); the initial conditions are not
   changed.  If Newton does not converge, AUTO is let to try from the state as it is, and a note says so.
   --------------------------------------------------------------------------------------------------------------------------------------------------- */
void do_init_data(int com);
int AutoEquilPrep=1;
int AutoStartOverrideOn=0;
double AutoStartX[MAXODE];
extern double last_ic[],NEWT_ERR,EVEC_ERR,BOUND;
extern int EVEC_ITER;
extern int (*rhs)();
void rooter(double *x,double err,double eps,double big,double *work,int *ierr,int maxit,int n);

static double auto_resid(const double *x,int n)
{
  double y[MAXODE],f[MAXODE],r=0.0;
  int i;
  for(i=0;i<n;i++)y[i]=x[i];
  (*rhs)(0.0,y,f,n);
  for(i=0;i<n;i++)if(fabs(f[i])>r)r=fabs(f[i]);
  return r;
}

/* Newton from a state: 1 if it converged to an equilibrium (x, with its residual in *res), else 0 */
static int auto_newton_from(const double *start,double *x,int n,double scale,double r0,double *res)
{
  double *work;
  int i,ierr=0;
  for(i=0;i<n;i++)x[i]=start[i];
  work=(double *)malloc(sizeof(double)*(size_t)(n*(2*n+5)+50));
  if(work==NULL)return 0;
  rooter(x,EVEC_ERR,NEWT_ERR,BOUND,work,&ierr,EVEC_ITER,n);
  free(work);
  if(ierr!=0)return 0;
  for(i=0;i<n;i++)if(!(fabs(x[i])<1.e300))return 0;
  *res=auto_resid(x,n);
  return (*res<=1.e-5*scale&&*res<=r0);
}

extern float **storage;
extern int storind,INFLAG,POIMAP,NMarkov,NFlags;
extern double TEND;

static void auto_prepare_equilibrium(void)
{
  int n=NODE,i,how=0;
  double x0[MAXODE],x[MAXODE],xe[MAXODE],r0,r1=0.0,scale=1.0,moved=0.0;
  AutoStartOverrideOn=0;
  if(!AutoEquilPrep||METHOD==DISCRETE||DelayFlag||n<1||n>MAXODE)return;
  for(i=0;i<n;i++){
    x0[i]=last_ic[i];
    if(fabs(x0[i])+1.0>scale)scale=fabs(x0[i])+1.0;
  }
  r0=auto_resid(x0,n);
  if(r0<=1.e-9*scale)return;                  /* it is an equilibrium already */

  /* 1. Newton from the initial conditions (it also reaches an equilibrium that is unstable) */
  if(auto_newton_from(x0,x,n,scale,r0,&r1))how=1;

  /* 2. Newton from the end of the stored trajectory: what Initialconds, Last would have made the initial conditions */
  if(!how&&INFLAG!=0&&storind>=2&&!POIMAP){
    for(i=0;i<n;i++)xe[i]=(double)storage[i+1][storind-1];
    if(auto_newton_from(xe,x,n,scale,auto_resid(xe,n)+r0,&r1))how=2;
  }

  /* 3. integrate from the initial conditions as (G)o does, and Newton from the end of that (or, if the solution has all but settled, the end itself) */
  if(!how&&METHOD!=6&&NMarkov==0&&NFlags==0&&!POIMAP&&TEND>0.0){
    do_init_data(M_IG);
    if(INFLAG!=0&&storind>=2){
      int finite=1;
      for(i=0;i<n;i++){
        xe[i]=(double)storage[i+1][storind-1];
        if(!(fabs(xe[i])<1.e300))finite=0;
      }
      if(finite){
        double re=auto_resid(xe,n);
        if(auto_newton_from(xe,x,n,scale,re+r0,&r1))how=3;
        else if(re<0.1*r0){for(i=0;i<n;i++)x[i]=xe[i];r1=re;how=4;}
      }
    }
  }

  if(!how){
    printf("AUTO: steady start: the starting state is not an equilibrium (residual %.2g) and neither Newton nor integrating from it found one; AUTO tries from it as it is.\n"
           "      Find an equilibrium first (Sing pts, Go), or integrate until the system is at rest.\n",r0);
    fflush(stdout);
    return;
  }
  for(i=0;i<n;i++){
    double d=fabs(x[i]-x0[i]);
    if(d>moved)moved=d;
    AutoStartX[i]=x[i];
  }
  moved/=scale;
  AutoStartOverrideOn=1;
  printf("AUTO: steady start: the starting state was not an equilibrium (residual %.2g); %s (moved %.2g of its size, residual %.2g)%s\n",
         r0,
         (how==1)?"Newton refined it to one":
         (how==2)?"Newton from the end of the stored trajectory (as Initialconds, Last) found one":
         (how==3)?"the system was integrated (as Initialconds, Go) and Newton from the end found one":
                  "the system was integrated (as Initialconds, Go); its end is used, since it has nearly settled",
         moved,r1,(moved>0.5)?" -- far from the state you started from":"");
  fflush(stdout);
}

/* ---------------------------------------------------------------------------------------------------------------------------------------------------
   The script verbs  auto open | steady | periodic | twopar | xaxis | yaxis   (xpp_script.c has the grammar).  They set what the dialogs of the AUTO window
   set and call what the menus call, but without asking a question, and with the answers in the arguments.  The parameter names are those that the
   Parameter button gives AUTO.
   --------------------------------------------------------------------------------------------------------------------------------------------------- */
static void auto_start_at_per_ex(int cls);
void do_init_data(int com);
int auto_par_slot(const char *name);
void auto_fit_y_padded(void);
int auto_goto_near(const char *par,double val,int branch,char *err,int errsize);
int auto_goto_brpt(int br,int pt,char *err,int errsize);

/* 1: after a run that a verb started, the vertical axis is fitted to the diagram (set to 0 by auto yaxis with a range) */
int AutoYFit=1;

int auto_verb_open(char *err,int len)
{
  if(Auto.exist==0)do_auto_win();
  if(Auto.exist==0){snprintf(err,len,"the AUTO window could not be opened");return 1;}
  return 0;
}

/* auto steady <parameter> <min> <max> [ds V] [append]: a new steady-state diagram, continued in that parameter between the two values */
int auto_verb_steady(const char *par,double lo,double hi,int haveds,double ds,int append,char *err,int len)
{
  int slot;
  if(auto_verb_open(err,len))return 1;
  if(METHOD==DISCRETE){snprintf(err,len,"this is for differential equations; use the menus for a map");return 1;}
  if(!(hi>lo)){snprintf(err,len,"the maximum (%g) must be larger than the minimum (%g)",hi,lo);return 1;}
  slot=auto_par_slot(par);
  if(slot<0){snprintf(err,len,"%s is not one of AUTO's parameters (see the Parameter button)",par);return 1;}
  if(!append&&NBifs>1)yes_reset_auto();     /* a new diagram, without asking */
  Auto.icp1=slot;
  Auto.rl0=lo;
  Auto.rl1=hi;
  Auto.xmin=lo;
  Auto.xmax=hi;
  if(Auto.plot==4)Auto.plot=2;             /* a diagram in one parameter */
  if(haveds)Auto.ds=ds;
  auto_view_changed();
  draw_bif_axes();
  NewPeriodFlag=0;
  TypeOfCalc=EQ1;
  Auto.ips=1;
  Auto.irs=0;
  Auto.itp=0;
  Auto.ilp=1;
  Auto.isw=1;
  Auto.isp=1;
  if(SuppressBP==1)Auto.isp=0;
  Auto.nfpar=1;
  AutoTwoParam=0;
  auto_prepare_equilibrium();
  do_auto(NO_OPEN_3,append?APPEND:OVERWRITE,Auto.itp);
  if(AutoYFit)auto_fit_y_padded();
  return 0;
}

/* auto orbit <parameter> <min> <max> [ds V] [append]: periodic orbits from the orbit that was integrated last (Run, Periodic), in that parameter.  The
   orbit is first made one period starting at the maximum, as Initialconds, Periodic does (auto_start_at_per_ex). */
int auto_verb_orbit(const char *par,double lo,double hi,int haveds,double ds,int append,char *err,int len)
{
  int slot;
  if(auto_verb_open(err,len))return 1;
  if(METHOD==DISCRETE){snprintf(err,len,"this is for differential equations; use the menus for a map");return 1;}
  if(INFLAG==0||storind<2){snprintf(err,len,"there is no orbit to start from: integrate first (Initialconds, Go)");return 1;}
  if(!(hi>lo)){snprintf(err,len,"the maximum (%g) must be larger than the minimum (%g)",hi,lo);return 1;}
  slot=auto_par_slot(par);
  if(slot<0){snprintf(err,len,"%s is not one of AUTO's parameters (see the Parameter button)",par);return 1;}
  if(!append&&NBifs>1)yes_reset_auto();
  Auto.icp1=slot;
  Auto.rl0=lo;
  Auto.rl1=hi;
  Auto.xmin=lo;
  Auto.xmax=hi;
  if(Auto.plot==4)Auto.plot=2;
  if(haveds)Auto.ds=ds;
  auto_view_changed();
  draw_bif_axes();
  auto_start_at_per_ex(append?APPEND:OVERWRITE);
  if(AutoYFit)auto_fit_y_padded();
  return 0;
}

/* auto periodic <Hopf point> [ds V]: the periodic orbits that start at the Hopf point that has just been grabbed (auto goto) */
int auto_verb_periodic(int haveds,double ds,char *err,int len)
{
  int t1,t2;
  if(Auto.exist==0||grabpt.flag==0||grabpt.lab==0){snprintf(err,len,"there is no grabbed point to start from");return 1;}
  t1=abs(grabpt.itp)%10;
  t2=abs(grabpt.itp)/10;
  if(!(t1==3||t2==3)){snprintf(err,len,"the grabbed point is not a Hopf point (HB)");return 1;}
  if(haveds)Auto.ds=ds;
  auto_new_per();
  if(AutoYFit)auto_fit_y_padded();
  return 0;
}

/* auto twopar <point> <second parameter> [ymin ymax] [ds V]: the curve in two parameters through the grabbed point (a fold, Hopf point, period
   doubling or torus point), as the Run button chooses it; the vertical axis is the second parameter */
int auto_verb_twopar(const char *par2,int haveY,double y0,double y1,int haveds,double ds,char *err,int len)
{
  int slot,t1,t2;
  if(Auto.exist==0||grabpt.flag==0||grabpt.lab==0){snprintf(err,len,"there is no grabbed point to start from");return 1;}
  slot=auto_par_slot(par2);
  if(slot<0){snprintf(err,len,"%s is not one of AUTO's parameters (see the Parameter button)",par2);return 1;}
  if(slot==Auto.icp1){snprintf(err,len,"the second parameter must not be the first one (%s)",par2);return 1;}
  t1=abs(grabpt.itp)%10;
  t2=abs(grabpt.itp)/10;
  if(!(t1==2||t2==2||t1==3||t2==3||t1==5||t2==5||t1==7||t2==7||t1==8||t2==8)){
    snprintf(err,len,"a curve in two parameters starts at a fold, Hopf, period-doubling or torus point; the grabbed point is none of these");
    return 1;
  }
  Auto.icp2=slot;
  Auto.plot=4;                               /* Two par */
  if(haveY){
    if(!(y1>y0)){snprintf(err,len,"the maximum (%g) must be larger than the minimum (%g)",y1,y0);return 1;}
    Auto.ymin=y0;Auto.ymax=y1;AutoYFit=0;
  }
  else AutoYFit=1;
  if(haveds)Auto.ds=ds;
  auto_view_changed();
  draw_bif_axes();
  if(t1==3||t2==3){auto_2p_hopf();}
  else if(t1==7||t2==7){auto_twopar_double();}
  else if(t1==8||t2==8){auto_torus();}
  else if(t1==2||t2==2){Auto.ips=1;auto_2p_limit(Auto.ips);}
  else {if(Auto.ips!=4)Auto.ips=2;auto_2p_limit(Auto.ips);}
  if(AutoYFit)auto_fit_y_padded();
  return 0;
}

int auto_verb_xaxis(double lo,double hi,char *err,int len)
{
  if(auto_verb_open(err,len))return 1;
  if(!(hi>lo)){snprintf(err,len,"the maximum (%g) must be larger than the minimum (%g)",hi,lo);return 1;}
  Auto.xmin=lo;
  Auto.xmax=hi;
  auto_view_changed();
  draw_bif_axes();
  redraw_diagram();
  return 0;
}

/* auto yaxis <var | hi var | mean var | norm | period | freq> [ymin ymax]: kind 0 is the maximum and minimum of a variable, 1 the maximum, 2 the average,
   3 the norm, 4 the period, 5 the frequency; with no range the axis is fitted to the diagram (now, if there is one, and after each run of a verb) */
int auto_verb_yaxis(int kind,const char *var,int haveY,double y0,double y1,char *err,int len)
{
  static const int plots[6]={2,0,11,1,3,10};
  int i;
  if(auto_verb_open(err,len))return 1;
  if(kind<0||kind>5){snprintf(err,len,"unknown kind of vertical axis");return 1;}
  if(kind<=2){
    find_variable((char *)var,&i);
    if(i<=0){snprintf(err,len,"%s is not a variable",var);return 1;}
    Auto.var=i-1;
  }
  if(haveY&&!(y1>y0)){snprintf(err,len,"the maximum (%g) must be larger than the minimum (%g)",y1,y0);return 1;}
  Auto.plot=plots[kind];
  if(haveY){Auto.ymin=y0;Auto.ymax=y1;AutoYFit=0;}
  else AutoYFit=1;
  auto_view_changed();
  draw_bif_axes();
  if(AutoYFit)auto_fit_y_padded();      /* saves the fitted window */
  else redraw_diagram();
  return 0;
}

/* ---------------------------------------------------------------------------------------------------------------------------------------------------
   The note at the end of a run: what ended it, and what to change if that was not what you wanted.  The core records the reason (AutoEndKind,
   see auto_syms.h).  The note is printed in the terminal, and shown in the third line of the information panel under the diagram and in the hint
   line below it, where the progress of the run was; it is not an error box, because the end of a run is not an error, and a message box would stop a
   script (script_message).
   --------------------------------------------------------------------------------------------------------------------------------------------------- */
void auto_report_end(dir)
     const char *dir;
{
  char what[300],tryit[300],pn[16]="the parameter",p2[16]="the second parameter";
  int ips=Auto.ips,first=(AutoEndStep<=2);
  if(AutoEndKind==AEND_NONE)return;
  if(Auto.icp1>=0&&Auto.icp1<NAutoPar)snprintf(pn,sizeof(pn),"%s",upar_names[AutoPar[Auto.icp1]]);
  if(Auto.icp2>=0&&Auto.icp2<NAutoPar)snprintf(p2,sizeof(p2),"%s",upar_names[AutoPar[Auto.icp2]]);
  what[0]=tryit[0]=0;
  switch(AutoEndKind){
  case AEND_NMAX:
    snprintf(what,sizeof(what),"Ended after %d steps: Nmax (%d) reached",AutoEndStep,Auto.nmx);
    snprintf(tryit,sizeof(tryit),"Raise Nmax in Numerics, or Run again from the last point.");
    break;
  case AEND_PAR:
    snprintf(what,sizeof(what),"Ended: %s=%.6g left [Par Min, Par Max]=[%g, %g]",pn,AutoEndVal,Auto.rl0,Auto.rl1);
    snprintf(tryit,sizeof(tryit),"Change Par Min/Par Max in Numerics to go further.");
    break;
  case AEND_NORM:
    snprintf(what,sizeof(what),"Ended: L2 norm %.4g left [Norm Min, Norm Max]=[%g, %g]",AutoEndVal,Auto.a0,Auto.a1);
    snprintf(tryit,sizeof(tryit),"Change Norm Min/Norm Max in Numerics to go further.");
    break;
  case AEND_ABORT:
    snprintf(what,sizeof(what),"Ended by ABORT or Esc at step %d",AutoEndStep);
    snprintf(tryit,sizeof(tryit),"Run again from the last point to continue.");
    break;
  case AEND_LOOP:
    snprintf(what,sizeof(what),"Ended: the branch has closed on itself (step %d)",AutoEndStep);
    snprintf(tryit,sizeof(tryit),"That is the whole branch: there is nothing further to follow.");
    break;
  case AEND_UZ:
    if(AutoTwoParam!=0&&AutoPar2Max>AutoPar2Min){
      snprintf(what,sizeof(what),"Ended: %s reached its bound [Par2 Min, Par2 Max]=[%g, %g]",p2,AutoPar2Min,AutoPar2Max);
      snprintf(tryit,sizeof(tryit),"Change Par2 Min/Par2 Max in Numerics to go further.");
    }
    else {
      snprintf(what,sizeof(what),"Ended at a user-defined stop value (step %d)",AutoEndStep);
      snprintf(tryit,sizeof(tryit),"The stop values are those of Usr period and Par2 Min/Max.");
    }
    break;
  case AEND_FAIL:
    if(first&&AutoStartIrs==0){          /* a new start, from the present state of the model */
      snprintf(what,sizeof(what),"Newton failed at the first step, from the starting point");
      if(ips==1)snprintf(tryit,sizeof(tryit),"Is it an equilibrium? Find one first (Sing pts, Go), or Grab a point.");
      else if(ips==2)snprintf(tryit,sizeof(tryit),"A limit cycle is needed: integrate until the orbit is one, then Run.");
      else snprintf(tryit,sizeof(tryit),"Check the starting orbit; raise Ntst and Ncol.");
    }
    else if(first){                     /* a restart from a grabbed point */
      snprintf(what,sizeof(what),"Newton failed at the first step from the grabbed point");
      if(AutoTwoParam!=0)snprintf(tryit,sizeof(tryit),"Lower Ds and Dsmax; the point may be too close to a codim-2 point.");
      else if(ips==1)snprintf(tryit,sizeof(tryit),"Lower Ds and Dsmax, or raise ITNW.");
      else snprintf(tryit,sizeof(tryit),"Raise Ntst, and lower Ds and Dsmax: the mesh or step is too coarse.");
    }
    else if(AutoFailKind==2){
      snprintf(what,sizeof(what),"Newton failed at step %d with a fixed step (IADS=0)",AutoEndStep);
      snprintf(tryit,sizeof(tryit),"Set IADS=1 so that AUTO may shorten the step, or lower Ds.");
    }
    else if(AutoFailKind==3){
      snprintf(what,sizeof(what),"Newton failed at step %d while switching branches",AutoEndStep);
      snprintf(tryit,sizeof(tryit),"Lower Ds or Dsmax and try the switch again.");
    }
    else {
      snprintf(what,sizeof(what),"Newton failed at step %d even at the smallest step (Dsmin=%g)",AutoEndStep,Auto.dsmin);
      if(AutoTwoParam!=0)snprintf(tryit,sizeof(tryit),"Lower Dsmin and Dsmax; the curve may leave the region where it exists.");
      else if(ips==1)snprintf(tryit,sizeof(tryit),"Lower Dsmin and Dsmax or raise ITNW; the solution may stop existing here.");
      else if(ips==2)snprintf(tryit,sizeof(tryit),"Lower Dsmin and Dsmax, raise Ntst; the orbit may be near a homoclinic.");
      else snprintf(tryit,sizeof(tryit),"Lower Dsmin and Dsmax, raise Ntst and Ncol; check the starting orbit.");
    }
    break;
  }
  if(what[0]==0)return;
  printf("AUTO: %s%s.  %s\n",dir,what,tryit);
  fflush(stdout);
  {
    char w1[320];
    snprintf(w1,sizeof(w1),"%s%s",dir,what);
    auto_show_end(w1,tryit);       /* in the AUTO window, if it is there (auto_x11.c) */
  }
}

static void do_auto_one(int iold,int isave,int itp);

/* Should the run that has just ended be made again the other way?  Only if the person asked for it (the Numerics field Both dirs, or @ bothdir=1), it
   was not stopped by hand, AUTO did run and could start, and the other direction is new:
     - a new start (from the present state of the model): yes;
     - a curve in two parameters (of folds, Hopf points, ...) started from a special point that was grabbed: yes, a curve goes both ways from a point;
     - a switch of branch at a branch point: yes, the new branch goes both ways;
     - anything else that restarts from a grabbed point: no.  From a Hopf point the orbits on the other side are the same cycles shifted by half a
       period, and from other points of a branch of one parameter the other direction only goes back over the branch that is there already.
   A homoclinic or heteroclinic run (ips=9) keeps the direction that it was started in: it is slow, and the other direction is rarely wanted. */
static int auto_both_dirs_wanted(void)
{
  int t;
  if(!AutoBothDir||AutoAbortFlag)return 0;
  if(AutoEndKind==AEND_NONE)return 0;
  if(AutoEndKind==AEND_FAIL&&AutoEndStep<=2)return 0;
  if(Auto.ips==9)return 0;
  if(AutoStartIrs==0)return 1;
  t=abs(grabpt.itp)%10;
  if(AutoTwoParam!=0)return (t>=1&&t<=8);
  if(Auto.isw==-1)return (t==1||t==6);
  return 0;
}

/* The other direction has nothing to do if the run started at, or beyond, the bound of the first parameter that its direction points to: it would be a
   branch of one point.  (psave: the parameters of the model before the run.) */
static int auto_other_dir_at_bound(const double *psave,int npsave)
{
  double p0,tol;
  if(Auto.icp1<0||Auto.icp1>=npsave)return 0;
  p0=psave[Auto.icp1];
  tol=1.e-12*(1.0+fabs(p0));
  if(-Auto.ds<0.0&&p0<=Auto.rl0+tol){
    printf("AUTO: the other direction (Ds=%g) was not made: the start (%g) is at Par Min (%g)\n",-Auto.ds,p0,Auto.rl0);
    fflush(stdout);
    return 1;
  }
  if(-Auto.ds>0.0&&p0>=Auto.rl1-tol){
    printf("AUTO: the other direction (Ds=%g) was not made: the start (%g) is at Par Max (%g)\n",-Auto.ds,p0,Auto.rl1);
    fflush(stdout);
    return 1;
  }
  return 0;
}

void do_auto(iold,isave,itp)
     int iold,isave;
     int itp;
{
  static int depth=0;      /* do_auto calls itself for a restart: only the outermost call reports, and makes the other direction */
  static double psave[8];  /* the parameters of the model before the run, for the second direction */
  static int npsave=0;
  char dir[40];
  if(depth==0){
    int ip;
    AutoEndKind=AEND_NONE;AutoFailKind=0;AutoAbortFlag=0;AutoProgOn=0;
    AutoStartIrs=Auto.irs;
    npsave=(NAutoPar>8)?8:NAutoPar;
    for(ip=0;ip<npsave;ip++)psave[ip]=constants[Auto_index_to_array[ip]];
  }
  depth++;
  do_auto_one(iold,isave,itp);
  depth--;
  if(depth==0){
    AutoProgOn=0;
    if(auto_both_dirs_wanted()&&auto_other_dir_at_bound(psave,npsave)){
      auto_report_end("");      /* the other direction would leave the range at once: it is not made */
    }
    else if(auto_both_dirs_wanted()){
      double ds=Auto.ds;
      snprintf(dir,sizeof(dir),"[Ds=%g] ",ds);
      auto_report_end(dir);                 /* the first direction */
      AutoEndKind=AEND_NONE;AutoFailKind=0;
      {   /* a run leaves the model at its last point: the other direction starts from where the first one did */
        int ip;
        for(ip=0;ip<npsave;ip++)constants[Auto_index_to_array[ip]]=psave[ip];
        evaluate_derived();
        redo_all_fun_tables();
      }
      Auto.ds=-ds;
      depth++;
      do_auto_one(iold,APPEND,itp);         /* the other one, from the same start, added to the diagram */
      depth--;
      Auto.ds=ds;
      snprintf(dir,sizeof(dir),"[Ds=%g] ",-ds);
      AutoProgOn=0;
      auto_report_end(dir);
    }
    else auto_report_end("");
    AutoStartOverrideOn=0;       /* the refined start was for this run */
  }
}

static void do_auto_one(iold,isave,itp)
     int iold,isave;
     int itp;
{
      int i_par,npar_saved;
      double par_saved[8];
      /* AUTO evaluates delayed arguments as the steady state x(t-tau)=x(t)
         (see func() in autpp.c).  That is right for equilibria and their
         fold curves, but periodic orbits, BVPs and homoclinics of a delay
         equation need genuine delayed arguments, which AUTO's collocation
         code does not provide (yet). */
      if(DelayFlag&&Auto.ips!=1){
        /* periodic orbits of a delay equation, started from the last simulation:
           dde_po.c / dde_po_xpp.c (not AUTO's collocation) */
        /* a grabbed Hopf point of a steady state branch (Auto.irs is its label) */
        if(Auto.ips==2&&AutoTwoParam==0&&Auto.irs>0&&
           (Auto.itp%10==3||abs(Auto.itp/10)==3)){
          dde_po_hopf_run();
          redraw_params();
          return;
        }
        /* Two-parameter continuation of a fold (LP) of cycles */
        if(Auto.ips==2&&AutoTwoParam==LPP2&&Auto.irs>0&&grabpt.ibr<0&&grabpt.itp%10==5){
          dde_po_fold2_run();
          redraw_params();
          return;
        }
        /* Two-parameter continuation of a torus (TR) point of cycles */
        if(Auto.ips==2&&AutoTwoParam==TR2&&Auto.irs>0&&grabpt.ibr<0&&grabpt.itp%10==8){
          dde_po_tr2_run();
          redraw_params();
          return;
        }
        /* Two-parameter continuation of a period doubling (PD) of cycles */
        if(Auto.ips==2&&AutoTwoParam==PD2&&Auto.irs>0&&grabpt.ibr<0&&grabpt.itp%10==7){
          dde_po_pd2_run();
          redraw_params();
          return;
        }
        /* Run -> Doubling on a PD point: follow the period-doubled branch */
        if(Auto.ips==2&&AutoTwoParam==0&&Auto.irs>0&&grabpt.ibr<0&&Auto.isw==-1){
          dde_po_pd_run();
          redraw_params();
          return;
        }
        /* Extend from a labeled point of a delay periodic branch (its orbit is kept in memory) */
        if(Auto.ips==2&&AutoTwoParam==0&&Auto.irs>0&&grabpt.ibr<0){
          dde_po_extend_run();
          redraw_params();
          return;
        }
        if(Auto.ips==2&&NewPeriodFlag==1&&Auto.irs==0&&AutoTwoParam==0){
          dde_po_run();
          redraw_params();
          return;
        }
        err_msg("AUTO cannot yet continue this kind of solution of a delay equation (only Start -> Periodic from a simulation or a Hopf point of a steady state, and Extend or Doubling of such a branch)");
        return;
      }
      redraw_auto_menus();
      
    set_auto(); /* this sets up all the continuation initialization 
                   it is equivalent to reading in auto parameters
                   and running init in auto 
		*/
 
    open_auto(iold); /* this copies the relevant files .s  to fort.3 */
    /* A new start (nothing copied to fort.3) whose diagram is kept: fort.3 is
       empty, so AUTO would number its labels and branch from 1 again and the
       new .s would overwrite the restart data of the points already in the
       diagram.  Number after the diagram's own and keep its restart data. */
    auto_append_s=0;
    auto_lab_floor=0;
    auto_br_floor=0;
    if(iold==NO_OPEN_3&&NBifs>1){
      diagram_max_ids(&auto_lab_floor,&auto_br_floor);
      auto_append_s=1;
    }
    /* AUTO writes each trial parameter value into the model and leaves the
       last one there; remember the values the model had */
    npar_saved=NAutoPar;
    if(npar_saved>8)npar_saved=8;
    for(i_par=0;i_par<npar_saved;i_par++)
      par_saved[i_par]=constants[Auto_index_to_array[i_par]];
    go_go_auto(); /* this complets the initialization and calls the 
                      main routines 
		  */
    /* plintf("AUTO opened it==%d\n",itp); */
    /*     run_aut(Auto.nfpar,itp); THIS WILL CHANGE TO gogoauto stuff */ 
    close_auto(isave); /* this copies fort.8 to the .s file and other 
                          irrelevant stuff 
		       */
    auto_append_s=0;
    auto_lab_floor=0;
    auto_br_floor=0;
    restore_auto_params(npar_saved,par_saved);
    
    if(RestartLabel!=0){
      printf("RestartLabel=%d itp=%d ips=%d nfpar=%d ilp=%d isw=%d isp=%d A2p=%d \n",RestartLabel,Auto.itp, Auto.ips,Auto.nfpar,Auto.ilp,Auto.isw,Auto.isp,AutoTwoParam);
      Auto.irs=RestartLabel;
      RestartLabel=0;
      do_auto(iold,isave, Auto.itp);
      
    }
     if(classify_cycle_ends()>0&&Auto.exist)redraw_diagram();   /* a branch of orbits whose period is growing: SNIC or homoclinic? */
     ping();
      redraw_params();
}


void set_auto() /* Caution - need to include NICP here */
{
  NAutoUzr=Auto.nper;
  printf("%d %d %d \n",Auto.nfpar,Auto.icp1,Auto.icp2);
  init_auto(NODE,Auto.nfpar,Auto.nbc,Auto.ips,Auto.irs,Auto.ilp,Auto.ntst,Auto.isp,
	    Auto.isw,Auto.nmx,Auto.npr,Auto.ds,Auto.dsmin,
	    Auto.dsmax,Auto.rl0,Auto.rl1,Auto.a0,Auto.a1,Auto.icp1,
	    Auto.icp2,Auto.icp3,Auto.icp4,Auto.icp5,Auto.nper,Auto.epsl,Auto.epsu,Auto.epss,Auto.ncol);
  
}
int auto_name_to_index(s)
     char *s;
{
  int i,in;
  find_variable(s,&in);
  if(in==0)return(10);
  in=find_user_name(PARAM_BOX,s);
  for(i=0;i<NAutoPar;i++)
    if(AutoPar[i]==in)return(i);
  return(-1);
}
int auto_par_to_name(index,s)
     int index;
     char *s;
{
  if(index==10){
    sprintf(s,"T");
    return(1);
  }
  if(index<0||index>8)return(0);
  sprintf(s,"%s",upar_names[AutoPar[index]]);
  return(1);
}


void auto_per_par()
{
  
  static char *m[]={"0","1","2","3","4","5","6","7","8","9"};
  static char key[]="0123456789";
  char values[10][MAX_LEN_SBOX];
  char bob[100],*ptr;
  static char *n[]={"Uzr1","Uzr2","Uzr3","Uzr4","Uzr5",
		      "Uzr6","Uzr7","Uzr8","Uzr9"};
  int status,i,in;
  char ch;
  ch=(char)auto_pop_up_list("Number",m,key,10,12,Auto.nper,10,10,no_hint,
		       Auto.hinttxt);
  for(i=0;i<10;i++)
    if(ch==key[i])Auto.nper=i;
  NAutoUzr=Auto.nper;
  if(Auto.nper>0){
    for(i=0;i<9;i++){
      auto_par_to_name(Auto.uzrpar[i],bob);


      sprintf(values[i],"%s=%g",bob,Auto.period[i]);
    }
    status=do_string_box(9,5,2,"AutoPer",n,values,45);
    if(status!=0)
      for(i=0;i<9;i++){
	ptr=get_first(values[i],"=");
	in=auto_name_to_index(ptr);
	if(in>=0){
	  Auto.uzrpar[i]=in;
	  ptr=get_next("@");
	  Auto.period[i]=atof(ptr);
	}
      }
  }
  for(i=0;i<9;i++){
    outperiod[i]=Auto.period[i];
    UzrPar[i]=Auto.uzrpar[i];
  }
  
}

/* auto parameters are 1-8 (0-7) and since there are only 8, need to associate them
   with real xpp parameters for which there may be many 
*/
void auto_params()
{
  static char *n[]={"*2Par1","*2Par2","*2Par3","*2Par4","*2Par5","*2Par6","*2Par7","*2Par8"};
  int status,i,in;
  char values[8][MAX_LEN_SBOX];
  for(i=0;i<8;i++){
    if(i<NAutoPar)  sprintf(values[i],"%s",upar_names[AutoPar[i]]);
    else values[i][0]='\0';/*sprintf(values[i],"");*/
  }
  status=do_string_box(8,8,1,"Parameters",n,values,38);
  if(status!=0){
    for(i=0;i<8;i++){
      if(i<NAutoPar){
	in=find_user_name(PARAM_BOX,values[i]);
	if(in>=0){
	  AutoPar[i]=in;
	  in=get_param_index(values[i]);
	  Auto_index_to_array[i]=in;
	  /* printf("%d -> %d %s\n",i,in, values[i]); */
	}
      }
    }
  }
}

/* One line of explanation for each field of the Numerics dialog (in the order of its names), shown under the fields as the pointer goes over them. */
static char *auto_num_hints[]={
 /* Ntst     */ "Mesh intervals for periodic orbits and BVPs. Raise it if an orbit comes out rough or Newton fails.",
 /* Nmax     */ "Most steps along a branch. If a run ends at Nmax, raise it, or Run again from the last point.",
 /* NPr      */ "A point is printed and labelled every NPr steps. Labelled points are the ones you can Grab.",
 /* Ds       */ "First step size. Its SIGN is the direction: negative decreases the parameter. AUTO adapts it later.",
 /* Dsmin    */ "Smallest step AUTO may take. If Newton fails even at this step the run stops (type MX).",
 /* Ncol     */ "Collocation points per mesh interval, for orbits and BVPs (2 to 7). 4 is usually right.",
 /* EPSL     */ "Newton convergence tolerance for the parameters (smaller is stricter).",
 /* Dsmax    */ "Largest step. Lower it if AUTO jumps to another branch, misses a fold or skips a stretch.",
 /* Par Min  */ "The run stops when the first parameter goes below this. Lower it to follow the branch further.",
 /* Par Max  */ "The run stops when the first parameter goes above this. Raise it to follow the branch further.",
 /* Norm Min */ "The run stops if the L2 norm of the solution falls below this.",
 /* Norm Max */ "The run stops if the L2 norm exceeds this: a way to stop an orbit that is only getting longer.",
 /* EPSU     */ "Newton convergence tolerance for the solution (smaller is stricter).",
 /* EPSS     */ "Tolerance for locating special points (folds, Hopf points, branch points).",
 /* IAD      */ "Adapt the mesh of an orbit to the solution every IAD steps (0: never).",
 /* MXBF     */ "Most branch points that AUTO treats along a branch; later ones are only noted.",
 /* IID      */ "Amount of diagnostic output in the terminal: 0 none, 2 normal, 4 a lot.",
 /* ITMX     */ "Most iterations used to locate a special point accurately.",
 /* ITNW     */ "Most Newton iterations per step. Raise it if you see No convergence while the step is still large.",
 /* NWTN     */ "Newton iterations after which the Jacobian is no longer recomputed (smaller: faster; larger: more robust).",
 /* IADS     */ "Adapt the step size every IADS steps. 0 keeps the step Ds fixed, and the run stops at the first Newton failure.",
 /* SuppBP   */ "1: do not look for branch points.",
 /* Par2 Min */ "Second parameter of a two-parameter run: the run stops when it goes below this. Both 0: no bound.",
 /* Par2 Max */ "Second parameter of a two-parameter run: the run stops when it goes above this. Both 0: no bound.",
 /* Both dirs*/ "1 (the default): a run that starts a branch is also made the other way, Ds with its sign changed. 0: one direction."
};

void auto_num_par()
{
  static char *n[]={"Ntst","Nmax","NPr","Ds","Dsmin","Ncol","EPSL",
		    "Dsmax","Par Min","Par Max","Norm Min","Norm Max",
                    "EPSU","EPSS","IAD","MXBF","IID","ITMX","ITNW","NWTN","IADS","SuppBP",
		    "Par2 Min","Par2 Max","Both dirs"};
  int status;
  char values[25][MAX_LEN_SBOX];
  sprintf(values[0],"%d",Auto.ntst);
  sprintf(values[1],"%d",Auto.nmx);
  sprintf(values[2],"%d",Auto.npr);
  sprintf(values[3],"%g",Auto.ds);
  sprintf(values[4],"%g",Auto.dsmin);
  sprintf(values[7],"%g",Auto.dsmax);
  sprintf(values[8],"%g",Auto.rl0);
  sprintf(values[9],"%g",Auto.rl1);
  sprintf(values[10],"%g",Auto.a0);
  sprintf(values[11],"%g",Auto.a1);
  sprintf(values[5],"%d",Auto.ncol);
  sprintf(values[6],"%g",Auto.epsl);
  sprintf(values[12],"%g",Auto.epsu);
  sprintf(values[13],"%g",Auto.epss);
  sprintf(values[14],"%d",aauto.iad);
  sprintf(values[15],"%d",aauto.mxbf);
  sprintf(values[16],"%d",aauto.iid);
  sprintf(values[17],"%d",aauto.itmx);
  sprintf(values[18],"%d",aauto.itnw);
  sprintf(values[19],"%d",aauto.nwtn);
  sprintf(values[20],"%d",aauto.iads);
  sprintf(values[21],"%d",SuppressBP); 
  sprintf(values[22],"%g",AutoPar2Min);
  sprintf(values[23],"%g",AutoPar2Max);
  sprintf(values[24],"%d",AutoBothDir);

  
  sbox_hints=auto_num_hints;
  status=do_string_box(25,7,4,"AutoNum",n,values,25);
  sbox_hints=NULL;
  if(status!=0){
    Auto.ntst=atoi(values[0]);
    Auto.nmx=atoi(values[1]);
    Auto.npr=atoi(values[2]);
    Auto.ds=atof(values[3]);
    Auto.dsmin=atof(values[4]);
    Auto.dsmax=atof(values[7]);
    Auto.rl0=atof(values[8]);
    Auto.rl1=atof(values[9]);
    Auto.a0=atof(values[10]);
    Auto.a1=atof(values[11]);
    Auto.ncol=atoi(values[5]);
    Auto.epsl=atof(values[6]);
    Auto.epsu=atof(values[12]);
    Auto.epss=atof(values[13]);
    aauto.iad=atoi(values[14]);
    aauto.mxbf=atoi(values[15]);
    aauto.iid=atoi(values[16]);
    aauto.itmx=atoi(values[17]);
    AutoPar2Min=atof(values[22]);
    AutoPar2Max=atof(values[23]);
    AutoBothDir=(atoi(values[24])!=0);
    aauto.itnw=atoi(values[18]);
    aauto.nwtn=atoi(values[19]);
    aauto.iads=atoi(values[20]);
    SuppressBP=atoi(values[21]);

    
  }

}    


/* The hints of the Axes form.  Which of its fields do anything depends on the plot type that was chosen in the menu just before, so the text is made for it. */
static char axes_hint_txt[7][200];
static char *axes_hints[7]={axes_hint_txt[0],axes_hint_txt[1],axes_hint_txt[2],axes_hint_txt[3],axes_hint_txt[4],axes_hint_txt[5],axes_hint_txt[6]};

static void auto_set_axes_hints(void)
{
  int p=Auto.plot;
  const char *what=(p==1)?"the norm":(p==3)?"the period":(p==10)?"the frequency":"the second parameter";
  if(p==0)snprintf(axes_hint_txt[0],200,"The variable on the vertical axis: its maximum along each orbit (for a steady state, its value).");
  else if(p==2)snprintf(axes_hint_txt[0],200,"The variable on the vertical axis: its maximum and its minimum along each orbit (for a steady state, its value).");
  else if(p==11)snprintf(axes_hint_txt[0],200,"The variable on the vertical axis: its average along each orbit.");
  else snprintf(axes_hint_txt[0],200,"Not used for this plot: the vertical axis is %s.",what);
  snprintf(axes_hint_txt[1],200,"The parameter on the horizontal axis. It must be one of AUTO's (see the Parameter button).");
  if(p==4)snprintf(axes_hint_txt[2],200,"The parameter on the vertical axis of this plot. It must be one of AUTO's, and not the main parameter.");
  else snprintf(axes_hint_txt[2],200,"Not used for this plot: only a two-parameter plot (Two par) has a second parameter.");
  snprintf(axes_hint_txt[3],200,"The left edge of the window, in the main parameter. (F)it sets the window from the diagram.");
  snprintf(axes_hint_txt[4],200,"The bottom edge of the window, in the units of the vertical axis.");
  snprintf(axes_hint_txt[5],200,"The right edge of the window, in the main parameter.");
  snprintf(axes_hint_txt[6],200,"The top edge of the window, in the units of the vertical axis.");
}

void auto_plot_par()
{


  static char *m[]={"Hi","Norm","hI-lo","Period","Two par","(Z)oom in","Zoom (O)ut",
		      "last 1 par", "last 2 par","Fit",
		    "fRequency","Average","Default","Scroll"};
  static char key[]="hniptzo12frads";
  char ch;


  static char *n[]={"*1Y-axis","*2Main Parm", "*2Secnd Parm", "Xmin", "Ymin",
		   "Xmax", "Ymax"};
  char values[7][MAX_LEN_SBOX];
  int  status,i;
  int ii1,ii2,ji1,ji2;
  int i1=Auto.var+1;
  char n1[15];
  ch=(char)auto_pop_up_list("Plot Type",m,key,14,10,Auto.plot,10,50,
		       aaxes_hint,Auto.hinttxt);
  if(ch==ESC) 
    return;
  for(i=0;i<5;i++)
    if(ch==key[i])Auto.plot=i;
    if(ch==key[10])Auto.plot=10;
    if(ch==key[11])Auto.plot=11;
  if(ch==key[5]){
    if(auto_rubber(&ii1,&ji1,&ii2,&ji2,RUBBOX)!=0){
      auto_zoom_in(ii1,ji1,ii2,ji2);
      auto_view_changed();
      redraw_diagram();
    }
    return;
  }
  
  if(ch==key[6]){
    if(auto_rubber(&ii1,&ji1,&ii2,&ji2,RUBBOX)!=0){
      auto_zoom_out(ii1,ji1,ii2,ji2);
      auto_view_changed();
      redraw_diagram();
    }
    return;
  }

  if(ch==key[7]){        /* Last 1 par */
    load_last_plot(1);
    if(auto_count_drawn()==0)auto_view_from_diagram(0);    /* the saved window shows none of the curves: take it from the diagram */
    redraw_diagram();                                      /* the curves too, not only the axes */
    return;
  }

  if(ch==key[8]){        /* Last 2 par */
    if(Old2p.set)load_last_plot(2);
    if(!Old2p.set||auto_count_drawn()==0){
      if(!auto_view_from_diagram(1)){
        auto_show_end("There is no curve in two parameters in the diagram yet","Run a two-parameter curve from a fold or Hopf point first.");
        return;
      }
      keep_last_plot(2);
    }
    redraw_diagram();
    return;
  }

  if(ch==key[9]){
    auto_fit();
    auto_view_changed();
    redraw_diagram();
    return;
  }
  if(ch==key[12]){
    auto_default();
    auto_view_changed();
    redraw_diagram();
    return;
  }
  if(ch==key[13]){
    auto_scroll_window();
    auto_view_changed();
    redraw_diagram();
    /* printf("I am done scrolling!!"); */
    return;
  }
  ind_to_sym(i1,n1);
  sprintf(values[0],"%s",n1);
  sprintf(values[1],"%s",upar_names[AutoPar[Auto.icp1]]);
  sprintf(values[2],"%s",upar_names[AutoPar[Auto.icp2]]);
  sprintf(values[3],"%g",Auto.xmin);
  sprintf(values[4],"%g",Auto.ymin);
  sprintf(values[5],"%g",Auto.xmax);
  sprintf(values[6],"%g",Auto.ymax);
  auto_set_axes_hints();
  sbox_hints=axes_hints;
  status=do_string_box(7,7,1,"AutoPlot",n,values,31);
  sbox_hints=NULL;
  if(status!=0){
    /*  get variable names  */
    find_variable(values[0],&i);
    if(i>0)
      Auto.var=i-1;
    /*  Now check the parameters  */
    i1=find_user_name(PARAM_BOX,values[1]);
    if(i1>=0){
      for(i=0;i<NAutoPar;i++){
	if(i1==AutoPar[i]){
	  Auto.icp1=i;

	}
      }
    }
     i1=find_user_name(PARAM_BOX,values[2]);
    if(i1>=0){
      for(i=0;i<NAutoPar;i++){
	if(i1==AutoPar[i]){
	  Auto.icp2=i;
	}
      }
    }

    Auto.xmin=atof(values[3]);
    Auto.ymin=atof(values[4]);
    Auto.xmax=atof(values[5]);
    Auto.ymax=atof(values[6]);
    draw_bif_axes();
    if(Auto.plot<4)keep_last_plot(1);
    if(Auto.plot==4)keep_last_plot(2);
    

    
}
}



void auto_default()
{
  Auto.xmin=auto_xmin;
  Auto.xmax=auto_xmax;
  Auto.ymin=auto_ymin;
  Auto.ymax=auto_ymax;
}



/* a window of no width or height (a flat curve) cannot be drawn: widen it by 0.1*max(|value|,1) on each side */
static void auto_unflat(double *lo,double *hi)
{
  double big=(fabs(*lo)>fabs(*hi))?fabs(*lo):fabs(*hi),c,pad;
  if(big<1.0)big=1.0;
  if(*hi-*lo>1.e-9*big)return;
  c=0.5*(*lo+*hi);
  pad=0.1*((fabs(c)>1.0)?fabs(c):1.0);
  *lo=c-pad;
  *hi=c+pad;
}

void auto_fit()
{
  double xlo=Auto.xmin,xhi=Auto.xmax,ylo=Auto.ymin,yhi=Auto.ymax;
  bound_diagram(&xlo,&xhi,&ylo,&yhi);     /* of the points that are drawn; unchanged if there are none */
  auto_unflat(&xlo,&xhi);
  auto_unflat(&ylo,&yhi);
  Auto.xmin=xlo;
  Auto.xmax=xhi;
  Auto.ymin=ylo;
  Auto.ymax=yhi;
}
  
void auto_zoom_in(i1,j1,i2,j2)
int i1,j1,i2,j2;
{
   double x1,y1,x2,y2;
   int temp;
   if(i1>i2){temp=i1;i1=i2;i2=temp;}
   if(j2>j1){temp=j1;j1=j2;j2=temp;}
   double dx = (Auto.xmax-Auto.xmin);
   double dy = (Auto.ymax-Auto.ymin);
   x1 = Auto.xmin+(double)(i1-Auto.x0)*(dx)/(double)Auto.wid;
   x2 = Auto.xmin+(double)(i2-Auto.x0)*(dx)/(double)Auto.wid;
   y1 = Auto.ymin+(double)(Auto.hgt+Auto.y0-j1)*(dy)/(double)Auto.hgt;
   y2 = Auto.ymin+(double)(Auto.hgt+Auto.y0-j2)*(dy)/(double)Auto.hgt;
 
   if((i1==i2)||(j1==j2))
   { 
   	  if (dx < 0){dx=-dx;}
	  if (dy < 0){dy=-dy;}
	  dx = dx/2;
	  dy = dy/2;
	  /*Shrink by thirds and center (track) about the point clicked*/
	  Auto.xmin=x1-dx/2;
	  Auto.xmax=x1+dx/2;
	  Auto.ymin=y1-dy/2;
	  Auto.ymax=y1+dy/2;
  }
  else
  {           
	  Auto.xmin=x1;
	  Auto.ymin=y1;
	  Auto.xmax=x2;
	  Auto.ymax=y2;     
  }
  	
}

void auto_zoom_out(i1,j1,i2,j2)
     int i1,j1,i2,j2;
{
   double x1=0.0,y1=0.0,x2=0.0,y2=0.0;
   int temp;
   double dx = (Auto.xmax-Auto.xmin);
   double dy = (Auto.ymax-Auto.ymin);
   double a1,a2,b1,b2;

   if(i1>i2){temp=i1;i1=i2;i2=temp;}
   if(j2>j1){temp=j1;j1=j2;j2=temp;}
   a1=(double)(i1-Auto.x0)/(double)Auto.wid;
      a2=(double)(i2-Auto.x0)/(double)Auto.wid;
      b1=(double)(Auto.hgt+Auto.y0-j1)/(double)Auto.hgt;
      b2=(double)(Auto.hgt+Auto.y0-j2)/(double)Auto.hgt;

   
   if((i1==i2)||(j1==j2))
   { 
   	  if (dx < 0){dx=-dx;}
	  if (dy < 0){dy=-dy;}
	  dx = dx*2;
	  dy = dy*2;
	  /*Shrink by thirds and center (track) about the point clicked*/
	  Auto.xmin=x1-dx/2;
	  Auto.xmax=x1+dx/2;
	  Auto.ymin=y1-dy/2;
	  Auto.ymax=y1+dy/2;
  }
  else
  {           
    x1=(a1*Auto.xmax-a2*Auto.xmin)/(a1-a2);
    x2=(Auto.xmin-Auto.xmax+a1*Auto.xmax-a2*Auto.xmin)/(a1-a2);
    y1=(b1*Auto.ymax-b2*Auto.ymin)/(b1-b2);
    y2=(Auto.ymin-Auto.ymax+b1*Auto.ymax-b2*Auto.ymin)/(b1-b2);
	  Auto.xmin=x1;
	  Auto.ymin=y1;
	  Auto.xmax=x2;
	  Auto.ymax=y2;
  }

} 
 


  

void auto_xy_plot(x,y1,y2,par1,par2,per,uhigh,ulow,ubar,a)
     double *x,*y1,*y2;
     double par1,par2,per,*uhigh,*ulow,*ubar,a;
{
 switch(Auto.plot){
  case HI_P:
    *x=par1;
    *y1=uhigh[Auto.var];
    *y2=*y1;
    break;
  case NR_P:
    *x=par1;
    *y1=a;
    *y2=*y1;
    break;
  case HL_P:
    *x=par1;
    *y1=uhigh[Auto.var];
    *y2=ulow[Auto.var];
    break;
  case AV_P:
    *x=par1;
    *y1=ubar[Auto.var];
    *y2=*y1;
    break;
  case PE_P:
    *x=par1;
    *y1=per;
    *y2=*y1;
    break;
  case FR_P:
    *x=par1;
    if(per>0)*y1=1./per;
    else *y1=0.0;
    *y2=*y1;
    break;
  case P_P:
    *x=par1;
    *y1=par2;
    *y2=*y1;
    break;
  }
}

int plot_point(flag2,icp1,icp2)
     int flag2,icp1,icp2;
{
  int j=1;
  if(icp1!=Auto.icp1)j=0;
  if(flag2>0&&icp2!=Auto.icp2)j=0;
  return(j);
}




void add_ps_point(par,per,uhigh,ulow,ubar,a,type,flg,lab,npar,icp1,icp2,flag2,
	  evr,evi)
     double *par,per,*uhigh,*ulow,*ubar,a,*evr,*evi;
     int type,icp1,icp2,flag2,flg,npar;
     /*int flag,lab;*/  
     int lab;
{
  double x,y1,y2,par1,par2=0;
  int type1=type;
  par1=par[icp1];
  if(icp2<NAutoPar)par2=par[icp2];
  auto_xy_plot(&x,&y1,&y2,par1,par2,per,uhigh,ulow,ubar,a);
  if(flg==0){
    Auto.lastx=x;
    Auto.lasty=y1;
  }
  if(flag2==0&&Auto.plot==P_P)
    {
  
       return;
     }
  if(flag2>0&&Auto.plot!=P_P){
  
    return;
  }

  if((flag2>0)&&(Auto.plot==P_P))
   type1=CSEQ;
  switch(type1){
 
  case CSEQ:
    if(Auto.plot==PE_P||Auto.plot==FR_P)break;
    if(icp1!=Auto.icp1)break;
    if(flag2>0&&Auto.icp2!=icp2)break;

    if(PS_Color){
      set_linestyle(1);
      if(flag2>0){pscolset2(flag2);if(flag2==HB2&&METHOD!=DISCRETE&&hopf_curve_sign(par,ubar,icp1,icp2)>0)set_linestyle(HB_sub_color-19);}
    }
    else 
      set_linestyle(8);
    line_abs((float)x,(float)y1,(float)Auto.lastx,(float)Auto.lasty);
    break;
  case CUEQ:
    if(Auto.plot==PE_P||Auto.plot==FR_P)break;
    if(icp1!=Auto.icp1)break;
    if(flag2>0&&Auto.icp2!=icp2)break;
    if(Auto.plot!=P_P)
      {if(PS_Color) set_linestyle(0);else set_linestyle(4);}
    else
      {
	pscolset2(flag2);
	if(flag2==HB2&&METHOD!=DISCRETE&&hopf_curve_sign(par,ubar,icp1,icp2)>0)set_linestyle(HB_sub_color-19);
      }
    line_abs((float)x,(float)y1,(float)Auto.lastx,(float)Auto.lasty);
    break;
  case UPER:
    if(PS_Color) 
      set_linestyle(9); 
    else 
      set_linestyle(0);
    if(icp1!=Auto.icp1)break;
    if(flag2>0&&Auto.icp2!=icp2)break;
    PointType=UPT;
   /*  plintf("UP: %g %g %g\n",x,y1,y2); */
    point_abs((float)x,(float)y1);
    point_abs((float)x,(float)y2);
    break;
  case SPER:
    if(PS_Color)
      set_linestyle(7);
    else
      set_linestyle(0);
    if(icp1!=Auto.icp1)break;
    if(flag2>0&&Auto.icp2!=icp2)break;
   /*  plintf("SP: %g %g %g\n",x,y1,y2); */
    PointType=SPT;
    point_abs((float)x,(float)y1);
    point_abs((float)x,(float)y2); 
    break;
  }

  Auto.lastx=x;
  Auto.lasty=y1;
}




void auto_line(x1i,y1i,x2i,y2i)
     double x1i,y1i,x2i,y2i;
{
  double xmin,ymin,xmax,ymax;
  float x1=x1i,x2=x2i,y1=y1i,y2=y2i;
  double x1d,x2d,y1d,y2d;
  float x1_out,y1_out,x2_out,y2_out;

  
  get_scale(&xmin,&ymin,&xmax,&ymax);
  set_scale(Auto.xmin,Auto.ymin,Auto.xmax,Auto.ymax);
  if(clip(x1,x2,y1,y2,&x1_out,&y1_out,&x2_out,&y2_out)){
    x1d=x1_out;
    x2d=x2_out;
    y1d=y1_out;
    y2d=y2_out;
    DLINE(x1d,y1d,x2d,y2d);
  }
 
  set_scale(xmin,ymin,xmax,ymax);
}
/* this bit of code is for writing points - it only saves what is
   in the current view

*/
int check_plot_type(int flag2,int icp1, int icp2)
{
  if(flag2==0 && Auto.plot==P_P)
    return 0;
  if(flag2>0  && Auto.plot!=P_P)
    return 0; 
  if(icp1!=Auto.icp1)
    return 0;
  if(flag2>0 && icp2!=icp2)
    return 0;
  return 1;

} 
/* The lines through a codim-2 point that was selected in the table (see codim2.c) */
static int c2_cross_on=0,c2_cicp1=0,c2_cicp2=0;
static double c2_cx=0.0,c2_cy=0.0;

void codim2_set_cross(double x,double y,int icp1,int icp2)
{
  c2_cross_on=1;
  c2_cx=x;
  c2_cy=y;
  c2_cicp1=icp1;
  c2_cicp2=icp2;
  if(Auto.exist&&Auto.plot==P_P)redraw_diagram();   /* redraws the diagram and then the lines */
}

void codim2_cross_off(void)
{
  c2_cross_on=0;
}

/* take the lines away (the diagram is drawn again without them), or ask whether they are there */
void codim2_hide_cross(void)
{
  if(!c2_cross_on)return;
  c2_cross_on=0;
  if(Auto.exist&&Auto.plot==P_P)redraw_diagram();
}

int codim2_cross_shown(void)
{
  return c2_cross_on;
}

void codim2_draw_cross(void)
{
  if(!c2_cross_on||!Auto.exist||Auto.plot!=P_P)return;
  if(Auto.icp1!=c2_cicp1||Auto.icp2!=c2_cicp2)return;
  if(c2_cx<Auto.xmin||c2_cx>Auto.xmax||c2_cy<Auto.ymin||c2_cy>Auto.ymax)return;
  LineWidth(auto_thin());
  autocol(0);
  auto_line(c2_cx,Auto.ymin,c2_cx,Auto.ymax);
  auto_line(Auto.xmin,c2_cy,Auto.xmax,c2_cy);
  refreshdisplay();
}

/* main plotting code  */ 
void add_point(par,per,uhigh,ulow,ubar,a,type,flg,lab,npar,icp1,icp2,icp3,icp4,flag2,
	  evr,evi)
     double *par,per,*uhigh,*ulow,*ubar,a,*evr,*evi;
     int type,icp1,icp2,icp3,icp4,flag2;
     int flg,lab,npar;
{
  double x,y1,y2,par1,par2=0;
  int ix,iy1,iy2,type1=type;
  int hbsign=0,hbgh=0;   /* first Lyapunov coefficient on a two-parameter Hopf curve: its sign (the colour of the curve) */
  double hbfrac=0.0;
  C2EVENT c2ev[C2_MAXEV];   /* codim-2 points found between the previous point and this one */
  int c2n=0,c2i;
  char bob[5];
  sprintf(bob,"%d",lab);
  par1=par[icp1];
  if(icp2<NAutoPar)par2=par[icp2];
auto_xy_plot(&x,&y1,&y2,par1,par2,per,uhigh,ulow,ubar,a); /* figure out who sits on axes */
  if(flg==0){
    Auto.lastx=x;
    Auto.lasty=y1;
  }
  ix=IXVal(x);
  iy1=IYVal(y1);
  iy2=IYVal(y2);
  autobw();
if(flag2==0&&Auto.plot==P_P) /* if the point was a 1 param run and we are in 2 param plot, skip */
    {
       plot_stab(evr,evi,NODE);
       refreshdisplay();
       return;
     }
if(flag2>0&&Auto.plot!=P_P){ /* two parameter and not in two parameter plot, just skip it */
    plot_stab(evr,evi,NODE);
    refreshdisplay();
    return;
  }

 if((flag2>0)&&(Auto.plot==P_P))
   type1=CSEQ;
 if(flag2==HB2&&Auto.plot==P_P&&METHOD!=DISCRETE&&icp1==Auto.icp1&&Auto.icp2==icp2)
   hbgh=hopf_curve_point(flg==0,par,ubar,icp1,icp2,upar_names[AutoPar[icp1]],upar_names[AutoPar[icp2]],&hbsign,&hbfrac);
 hbgh=0;   /* generalised Hopf points are found, and drawn, together with the others below */
 if((flag2==HB2||flag2==LPE2)&&Auto.plot==P_P&&METHOD!=DISCRETE&&icp1==Auto.icp1&&Auto.icp2==icp2){
   c2n=codim2_stream(flag2==HB2?C2_HB:C2_LP,flg==0,par,ubar,icp1,icp2,c2ev);
   for(c2i=0;c2i<c2n;c2i++)
     codim2_record(&c2ev[c2i],icp1,icp2,2.e-3*(Auto.xmax-Auto.xmin),2.e-3*(Auto.ymax-Auto.ymin));
 }
 switch(type1){
  
  case CSEQ:
    if(Auto.plot==PE_P||Auto.plot==FR_P)break;
    if(icp1!=Auto.icp1)break;
    if(flag2>0&&Auto.icp2!=icp2)break;
    LineWidth(auto_thick());
    colset(type);
    if(flag2>0){colset2(flag2);if(hbsign>0)autocol(HB_sub_color);}
    auto_line(x,y1,Auto.lastx,Auto.lasty);
    autobw();
    break;
  case CUEQ:
    if(Auto.plot==PE_P||Auto.plot==FR_P)break;
    if(icp1!=Auto.icp1)break;
    if(flag2>0&&Auto.icp2!=icp2)break;
    LineWidth(auto_thin());
        colset(type);
	if(flag2>0){colset2(flag2);if(hbsign>0)autocol(HB_sub_color);}
    auto_line(x,y1,Auto.lastx,Auto.lasty);
    autobw();
    break;
  case UPER:
    if(icp1!=Auto.icp1)break;
    if(flag2>0&&Auto.icp2!=icp2)break;
    LineWidth(auto_thin());
        colset(type);
	if(flag2>0){colset2(flag2);if(hbsign>0)autocol(HB_sub_color);}
    if(chk_auto_bnds(ix,iy1))Circle(ix,iy1,3);
    if(chk_auto_bnds(ix,iy2))Circle(ix,iy2,3);
    autobw();
    break;
  case SPER:
    if(icp1!=Auto.icp1)break;
    if(flag2>0&&Auto.icp2!=icp2)break;
    LineWidth(auto_thin());
        colset(type);
	if(flag2>0){colset2(flag2);if(hbsign>0)autocol(HB_sub_color);}
    if(chk_auto_bnds(ix,iy1))FillCircle(ix,iy1,3);
    if(chk_auto_bnds(ix,iy2))FillCircle(ix,iy2,3);
    autobw();
    break;
  }
  if(lab!=0){
    if(icp1==Auto.icp1){
      if(flag2==0||(flag2>0&&Auto.icp2==icp2)){
	LineWidth(auto_thin());
        if(chk_auto_bnds(ix,iy1)){
	ALINE(ix-4,iy1,ix+4,iy1);
	ALINE(ix,iy1-4,ix,iy1+4); }
	if(chk_auto_bnds(ix,iy2)){
	ALINE(ix-4,iy2,ix+4,iy2);
	ALINE(ix,iy2-4,ix,iy2+4);}
	if(chk_auto_bnds(ix,iy1)){
	  const char *be=branch_end_note(lab);   /* SNIC, SNIC?, HOM? or LPO at the end of a branch of orbits */
	  ATEXT(ix+8,iy1+8,bob);
	  if(be!=NULL){
	    /* a small diamond on the point itself and the note just beside it, above the number of the label */
	    ALINE(ix-5,iy1,ix,iy1-5);ALINE(ix,iy1-5,ix+5,iy1);ALINE(ix+5,iy1,ix,iy1+5);ALINE(ix,iy1+5,ix-5,iy1);
	    /* HOM? and SNIC above the point, LPO below the number of its label: the orbits at the end of a branch pile up in one place */
	    ATEXT(ix+9,(strcmp(be,"LPO")==0)?iy1+22:iy1-5,(char *)be);
	  }
	}
      }
    }
  }

  for(c2i=0;c2i<c2n;c2i++){   /* codim-2 points between the previous point and this one */
    double xm=Auto.lastx+c2ev[c2i].frac*(x-Auto.lastx),ym=Auto.lasty+c2ev[c2i].frac*(y1-Auto.lasty);
    int ixm=IXVal(xm),iym=IYVal(ym);
    if(chk_auto_bnds(ixm,iym)){
      LineWidth(auto_thin());
      autocol(0);
      FillCircle(ixm,iym,4);
      ATEXT(ixm+8,iym-8,c2_names[c2ev[c2i].type]);
    }
  }
  Auto.lastx=x;
  Auto.lasty=y1;
   plot_stab(evr,evi,NODE);
  refreshdisplay();
}
  


void get_bif_sym(at,itp)
     char *at;
     int itp;
{
  int i=itp%10;
  switch(i){
  case 1:
  case 6:
    sprintf(at,"BP");
    break;
  case 2:
  case 5:
    sprintf(at,"LP");
    break;
  case 3:
    sprintf(at,"HB");
    break;
  case -4:
    sprintf(at,"UZ");
    break;
  case 7:
    sprintf(at,"PD");
    break;
  case 8:
    sprintf(at,"TR");
    break;
  case 9:
    sprintf(at,"EP");
    break;
  case -9:
    sprintf(at,"MX");
    break;
  default:
    sprintf(at,"  ");
    break;
  }
}
    
/* The name of a stored point: get_bif_sym, with the fold of a periodic orbit told from the fold of an equilibrium (see auto_syms.h).  AUTO gives
   the branches of periodic orbits of a one-parameter continuation a negative branch number (stplbv: ibrs=-ibr when ips==2 and isw is not 2) and every
   other kind of problem a positive one, so that is what tells a fold of cycles from the fold of a boundary-value problem of another kind, such as a
   homoclinic orbit, whose period slot holds its truncation time. */
void get_diag_sym(at,itp,ibr)
     char *at;
     int itp,ibr;
{
  if(itp%10==5&&ibr<0)sprintf(at,"%s",CYCLE_FOLD_SYM);
  else get_bif_sym(at,itp);
}

void info_header(flag2,icp1,icp2)
     int icp1,icp2,flag2;
{
  char bob[80];
  char p1name[12],p2name[12];
 
  sprintf(p1name,"%s",upar_names[AutoPar[icp1]]);
  if(icp2<NAutoPar)sprintf(p2name,"%s",upar_names[AutoPar[icp2]]);
  else sprintf(p2name,"   ");
  SmallBase();
  sprintf(bob,"  Br  Pt Ty  Lab %10s %10s       norm %10s     period",
	  p1name,
	  p2name,
	  uvar_names[Auto.var]);
  draw_auto_info(bob,10,DCURYs+1);
  
}
	  
void new_info(ibr,pt,ty,lab,par,norm,u0,per,flag2,icp1,icp2)
     int ibr,pt,lab,icp1,icp2,flag2;
     double per,*par,u0,norm;
     char *ty;
{
  char bob[80];
  double p1,p2=0.0;
  clear_auto_info();
  info_header(flag2,icp1,icp2);
  p1=par[icp1];
  if(icp2<NAutoPar)p2=par[icp2];
  sprintf(bob,"%4d %4d %2s %4d %10.4g %10.4g %10.4g %10.4g %10.4g",
	  ibr,pt,ty,lab,p1,p2,norm,u0,per);
  draw_auto_info(bob,10,2*DCURYs+2);
  /* SmallGr(); */
  refreshdisplay();
}


void traverse_out(d,ix,iy,dodraw)
     int *ix,*iy;
     int dodraw;
     DIAGRAM *d;
{
  double norm,per,*par,par1,par2=0,*evr,*evi;
  int pt,itp,ibr,lab,icp1,icp2,flag2;
  double x,y1,y2;
  char symb[3];
  if (d==NULL)
  {
  	/*err_msg("Can not traverse to NULL diagram.");*/
	return;
  }
  norm=d->norm;
  par=d->par;

  per=d->per;
  lab=d->lab;
  itp=d->itp;
  ibr=d->ibr;
  icp1=d->icp1;
  icp2=d->icp2;
  flag2=d->flag2;
  pt=d->ntot;
  
  evr=d->evr;
  evi=d->evi;
 
  get_diag_sym(symb,itp,ibr);
 par1=par[icp1];
  if(icp2<NAutoPar)par2=par[icp2];  
    auto_xy_plot(&x,&y1,&y2,par1,par2,per,d->uhi,d->ulo,d->ubar,norm);
  
    *ix=IXVal(x);
    *iy=IYVal(y1);
    if (dodraw==1)
    {
    	XORCross(*ix,*iy);
  	plot_stab(evr,evi,NODE);
  	new_info(ibr,pt,symb,lab,par,norm,d->u0[Auto.var],per,flag2,icp1,icp2);
  	sptable_grab_moved();     /* the table of labelled points follows the grab */
    }
    if(lab>0 && load_all_labeled_orbits>0)
      load_auto_orbitx(ibr,1,lab,per);

}
     
   



void do_auto_win()
{
  char bob[256];
  if(Auto.exist==0){
    if(NODE>NAUTO){
   sprintf(bob,"Auto restricted to less than %d variables",NAUTO);
      err_msg(bob);
      return;
    }
    make_auto("It's AUTO man!","AUTO");
    Auto.exist=1;
    
  }

}

void load_last_plot(flg)
     int flg;
{
 if(flg==1) {/* one parameter */
  Auto.xmin=Old1p.xmin;
  Auto.xmax=Old1p.xmax;
  Auto.ymin=Old1p.ymin;
  Auto.ymax=Old1p.ymax;
  Auto.icp1=Old1p.icp1;
  Auto.icp2=Old1p.icp2;
  Auto.plot=Old1p.plot;
 Auto.var=Old1p.var;
}
if(flg==2) {/* two parameter */
  Auto.xmin=Old2p.xmin;
  Auto.xmax=Old2p.xmax;
  Auto.ymin=Old2p.ymin;
  Auto.ymax=Old2p.ymax;
  Auto.icp1=Old2p.icp1;
  Auto.icp2=Old2p.icp2;
  Auto.plot=Old2p.plot;
 Auto.var=Old2p.var;
}

}
void keep_last_plot(flg)
     int flg;
{
  if(flg==1){ /* one parameter */
    Old1p.xmin=Auto.xmin;
    Old1p.xmax=Auto.xmax;
    Old1p.ymin=Auto.ymin;
    Old1p.ymax=Auto.ymax;
    Old1p.icp1=Auto.icp1;
    Old1p.icp2=Auto.icp2;
    Old1p.plot=Auto.plot;
    Old1p.var=Auto.var;
    Old1p.set=1;
  }
  if(flg==2){
    Old2p.xmin=Auto.xmin;
    Old2p.xmax=Auto.xmax;
    Old2p.ymin=Auto.ymin;
    Old2p.ymax=Auto.ymax;
    Old2p.icp1=Auto.icp1;
    Old2p.icp2=Auto.icp2;
    Old2p.plot=P_P;
    Old2p.var=Auto.var;
    Old2p.set=1;
  }
}

/* The window of the view that is showing was changed (by Fit, zoom, scroll, Default, the dialog or a script line): keep it for Last 1 par / Last 2 par. */
void auto_view_changed(void)
{
  keep_last_plot(Auto.plot==P_P?2:1);
}

void init_auto_win()
{
  int i;
  if(NODE>NAUTO)return;
  start_diagram(NODE); 
  for(i=0;i<10;i++){
    Auto.period[i]=11.+3.*i;
    Auto.uzrpar[i]=10;
    outperiod[i]=Auto.period[i];
    UzrPar[i]=10;
  }
  NAutoPar=8;
  if(NUPAR<8)NAutoPar=NUPAR;
  for(i=0;i<NAutoPar;i++)AutoPar[i]=i;
  for(i=0;i<NAutoPar;i++){
    Auto_index_to_array[i]=get_param_index(upar_names[AutoPar[i]]);
    /* printf("%d -> %d, %s \n",i,Auto_index_to_array[i],upar_names[AutoPar[i]]); */
  }
  Auto.nper=0;
  grabpt.flag=0;  /*  no point in buffer  */
  Auto.exist=0;
  blrtn.irot=0;
  for(i=0;i<NODE;i++)
    blrtn.nrot[i]=0;
 blrtn.torper=TOR_PERIOD;
 create_auto_file_name();
 
/*  Control -- done automatically   */
  Auto.irs=0;
  Auto.ips=1;
  Auto.isp=1;
    if(SuppressBP==1) Auto.isp=0;
  Auto.ilp=1;
  Auto.isw=1;
  Auto.nbc=NODE;
  Auto.nfpar=1;
  HomoFlag=0;
/*  User controls this      */
  Auto.ncol=auto_ncol;
  Auto.ntst=auto_ntst;
  Auto.nmx=auto_nmx;
  Auto.npr=auto_npr;
  Auto.ds=auto_ds;
  Auto.dsmax=auto_dsmax;
  Auto.dsmin=auto_dsmin;
  Auto.rl0=auto_rl0;
  Auto.rl1=auto_rl1;
  Auto.a0=auto_a0;
  Auto.a1=auto_a1;
  
  Auto.epsl=auto_epsl;
    Auto.epsu=auto_epsu;
  Auto.epss=auto_epss;


/* The diagram plotting stuff    */

  Auto.xmax=auto_xmax;
  Auto.xmin=auto_xmin;
  Auto.ymax=auto_ymax;
  Auto.ymin=auto_ymin;
  Auto.plot=HL_P;
  Auto.var=auto_var;

 
/* xpp parameters    */
  
  Auto.icp1=0;
  Auto.icp2=1;
   Auto.icp3=1;
  Auto.icp4=1;
  Auto.icp5=1;
  keep_last_plot(1);
  keep_last_plot(2);
  Old2p.set=0;      /* nothing has been chosen for the two-parameter view yet: Last 2 par takes it from the diagram */
  aauto.iad=auto_iad;
  aauto.mxbf=auto_mxbf;
  aauto.iid=auto_iid;
  aauto.itmx=auto_itmx;
  aauto.itnw=auto_itnw;
  aauto.nwtn=auto_nwtn;
  aauto.iads=auto_iads;
  xAuto.nunstab=1;
  xAuto.nstab=NODE-1;
}

void plot_stab(evr,evi,n)
     int n;
     double *evr,*evi;
{
  int i,ix,iy;
  int r=Auto.st_wid;

  double x,y;
  LineWidth(0);
  clr_stab();
  for(i=0;i<n;i++){
    x=evr[i];
    if(x<-1.95)x=-1.95;
    if(x>1.95)x=1.95;
    y=evi[i];
    if(y<-1.95)y=-1.95;
    if(y>1.95)y=1.95;
    x=r*(x+2.0)/4.0;
    y=r-r*(y+2.0)/4.0;
    ix=(int)x;
    iy=(int)y;
    auto_stab_line(ix-2,iy,ix+2,iy);
    auto_stab_line(ix,iy-2,ix,iy+2);
  }
}
    


int yes_reset_auto()
{
  char string[256];
  if(NBifs<=1)return(0);
 kill_diagrams();
 FromAutoFlag=0;
    NBifs=1;
    grabpt.flag=0;
    sprintf(string,"%s.b",this_auto_file);
    deletef(string);
    sprintf(string,"%s.d",this_auto_file);
    deletef(string);
    sprintf(string,"%s.s",this_auto_file);
    deletef(string);
    mark_flag=0;
    return 1;
}
int reset_auto()
{
  char ch;
    if(NBifs<=1)return(0);
    ch=(char)TwoChoice("YES","NO","Destroy AUTO diagram & files","yn");
    if(ch!='y')return(0);
   
  return(yes_reset_auto());
}

void auto_grab()
{
  traverse_diagram();
 /* redraw_auto_menus();
   */ 
} 

void auto_next()
{

  static char *m[]={"EP","HB","LP","PD","MX"};
  /*static char *m[]={"Fixed period","Extend"}; */
  static  char key[]="ehlpm";
  char ch;
  ch=(char)auto_pop_up_list("Special Point",m,key,5,13,0,10,10,
		       no_hint,Auto.hinttxt);
   if(ch=='e'){
    /*auto_new_per();*/
    printf("End point\n");
    return;
  }
  if(ch=='h'){
     printf("Hopf point\n");
     /* auto_2p_fixper();*/
     
    return;
  }
  if(ch=='l'){ 
     printf("Limit point\n");
     /* auto_2p_fixper();*/
     
    return;
  }
  if(ch=='p'){
     printf("Periodic point\n");
     /* auto_2p_fixper();*/
     
    return;
  }
  if(ch=='m'){ 
     printf("Max point\n");
     /* auto_2p_fixper();*/
     
    return;
  }
  /*traverse_diagram();
  */
 /* redraw_auto_menus();
   */ 
} 

void get_start_period(p)
     double *p;
{
 *p=storage[0][storind-1];
}
void find_best_homo_shift(int n)
/* this code looks for the best value
    of the shift to be close as possible to the saddle 
    point of the homoclinic when starting from a 
    long periodic orbit
*/
{
  int i,j;
  double dmin=10000.0;
  double d;
  double tshift=0.0;
  for(i=0;i<storind;i++){
    d=0.0;
    for(j=0;j<n;j++){
      d+=fabs(storage[j+1][i]-homo_l[j]);
    }
    if(d<dmin){
      dmin=d;
      tshift=storage[0][i];
    }
  }
  HOMO_SHIFT=tshift;
  printf("shifting %g\n",HOMO_SHIFT);
}
void get_shifted_orbit(u,t,p,n)
     double t,p,*u;
     int n;
{
  double ts,t1,t2;
  int i,i1,i2,ip,j;
  double v1,v2,lam;
  if(t>1.0)t-=1.0;
  if(t<0.0)t+=1.0;
  ts=fmod(t*p+HOMO_SHIFT,p);
  for(i=0;i<storind;i++){
    ip=(i+1)%storind;
    if((ts>=storage[0][i])&&(ts<storage[0][ip])){
      i1=i;
      i2=ip;
      lam=ts-storage[0][i];
      for(j=0;j<n;j++)
	u[j]=(1.0-lam)*storage[j+1][i1]+lam*storage[j+1][i2];
      break;
    }
  }
}
void get_start_orbit(u,t,p,n)
     double t,p;
     double *u;
     int n;
{
  double tnorm,lam;
  int i1,i2,j;
  if(t>1.0)t-=1.0;
  if(t<0.0)t+=1.0;
  tnorm=t*(storind-1);
  i1=(int)tnorm;
  i2=i1+1;
  if(i2>=storind)i2-=storind;
  lam=(tnorm-(double)i1);

   for(j=0;j<n;j++)
    u[j]=(1.0-lam)*storage[j+1][i1]+lam*storage[j+1][i2];
}
  
void auto_start_choice()
{
  static char *m[]={"Steady state","Periodic","Bdry Value","Homoclinic","hEteroclinic"};
  static  char key[]="spbhe";
  char ch;
  HomoFlag=0;
  if(METHOD==DISCRETE){
    auto_new_discrete();
    return;
  }
  ch=(char)auto_pop_up_list("Start",m,key,5,13,0,10,10,arun_hint,
		       Auto.hinttxt);
   if(ch=='s'){
    auto_new_ss();
    return;
  }
  if(ch=='p'){
  auto_start_at_per();
    return;
  }
 if(ch=='b'){
   Auto.nbc=NODE;
   auto_start_at_bvp();
   return;
 }
 if(ch=='h'){
   HomoFlag=1;
   auto_start_at_homoclinic();
     return;
   }
     
 /*  Auto.nbc=NODE-1;
   auto_start_at_bvp();
   } */
 if(ch=='e'){
   HomoFlag=2;
   auto_start_at_homoclinic();
   return;
 }

  redraw_auto_menus();
}


void torus_choice()
{
  static char *m[]={"Two Param","Fixed period","Extend"};
  /*static char *m[]={"Fixed period","Extend"}; */
  static  char key[]="tfe";
  char ch;
  ch=(char)auto_pop_up_list("Torus",m,key,3,10,0,10,10,
		       no_hint,Auto.hinttxt);
   if(ch=='e'){
    auto_new_per();
    return;
  }
  if(ch=='f'){
      auto_2p_fixper();
    return;
  }
  if(ch=='t'){
    auto_torus();
    return;
    } 
  redraw_auto_menus();
}
 
void per_doub_choice()
{
  static char *m[]={"Doubling","Two Param","Fixed period","Extend"};
  static  char key[]="dtfe";
  char ch;
  ch=(char)auto_pop_up_list("Per. Doub.",m,key,4,10,0,10,10,no_hint,Auto.hinttxt);
  if(ch=='d'){
    auto_period_double();
    return;
  }
   if(ch=='e'){
    auto_new_per();
    return;
  }
  if(ch=='f'){
      auto_2p_fixper();
    return;
  }
  if(ch=='t'){
    auto_twopar_double();
    return;
  }
  redraw_auto_menus();
}
  
void periodic_choice()
{
  static char *m[]={"Extend","Fixed Period"};
  static  char key[]="ef";
  char ch;
  ch=(char)auto_pop_up_list("Periodic ",m,key,2,14,0,10,10,
		       no_hint,Auto.hinttxt);
  if(ch=='e'){
    auto_new_per();
    return;
  }
  if(ch=='f'){
    auto_2p_fixper();
    return;
  }

  redraw_auto_menus();
}


void hopf_choice()
{
  static char *m[]={"Periodic","Extend","New Point","Two Param"};
  static  char key[]="pent";
  char ch;
  if(METHOD==DISCRETE){
    auto_2p_hopf();
    return;
  }

  ch=(char)auto_pop_up_list("Hopf Pt",m,key,4,10,0,10,10,
		       no_hint,Auto.hinttxt);
  if(ch=='p'){
    auto_new_per();
    return;
  }
  if(ch=='e'){
    auto_extend_ss();
    return;
  }
  if(ch=='n'){
    auto_new_ss();
    return;
  }
  if(ch=='t'){
    auto_2p_hopf();
    return;
  }
  redraw_auto_menus();
}


void auto_run()
{
  int itp1,itp2,itp,ips;
  char ch;
  if(grabpt.flag==0){   /* the first call to AUTO   */
    auto_start_choice();
    ping();return;
  }
  if(grabpt.lab==0){
    ch=(char)TwoChoice("YES","NO","Not Labeled Pt: New Start?","y");
    if(ch=='y')auto_start_diff_ss();
    ping();return;
  }
    
  itp=grabpt.itp;
  itp1=itp%10;
  itp2=abs(itp/10);
  /* printf("%d %d %d\n",itp,itp1,itp2); */
  ips=Auto.ips;
  /*  printf(" ips=%d itp=%d itp1= %d itp2=%d\n",ips,itp,itp1,itp2); */
  if(itp1==3||itp2==3){  /* its a HOPF Point  */
    hopf_choice();
    ping();return;
  }
  if(itp1==7||itp2==7){ /* period doubling */
    per_doub_choice();
    ping();return;
  }
  if(ips==9){
    auto_homo_choice(itp);
    ping(); return;
  }
  if(itp1==2||itp2==2){ /* limit point */
     Auto.ips=1;
     auto_2p_limit(Auto.ips);
    ping();return;
  }
  if(itp1==5||itp2==5){ /* limit pt of periodic or BVP */
    if(Auto.ips!=4)
      Auto.ips=2;  /* this is a bit dangerous - the idea is that
                      if you are doing BVPs, then that is all you are
                      doing  
		   */
    auto_2p_limit(Auto.ips);
    ping(); return;
  }
  if(itp1==6||itp2==6||itp1==1||itp2==1){ /* branch point  */ 

    
  auto_branch_choice(grabpt.ibr,ips);
    ping();
    return; /* 
    
    if(grabpt.ibr<0&&ips==2)
      auto_switch_per();
    else 
      if(ips==4)
	auto_switch_bvp();
      else
	auto_switch_ss();
    ping();
    return;   */
  }
  if(itp1==8||itp2==8){ /* Torus 2 parameter */
    torus_choice();
    ping();
    return;
  }
  if(grabpt.ibr<0) { /* its a periodic -- just extend it  */
    periodic_choice();
    ping();return;
  }
  if(grabpt.ibr>0&&ips!=4){ /*  old steady state -- just extend it  */
    auto_extend_ss();
    ping();return;
  }
  if(grabpt.ibr>0&&ips==4){
    auto_extend_bvp();
    ping();
    return;
  }
}

void auto_homo_choice(int itp)
{
  /* printf("in choice: itp=%d\n",itp); */
  if(itp!=5)
    auto_extend_homoclinic();
  
}
void auto_branch_choice(ibr,ips)
     int ibr,ips;
{

  static char *m[]={"Switch","Extend","New Point","Two Param"};
  static  char key[]="sent";
  char ch;
  int ipsuse;
  ch=(char)auto_pop_up_list("Branch Pt",m,key,4,10,0,10,10,
		       no_hint,Auto.hinttxt);


  if(ch=='s'){
       if(ibr<0&&ips==2)
      auto_switch_per();
    else 
      if(ips==4)
	auto_switch_bvp();
      else
	auto_switch_ss();
    return;
  }
  if(ch=='e'){
    auto_extend_ss();
    return;
  }
  if(ch=='n'){
    auto_new_ss();
    return;
  }
  if(ch=='t'){
 
    ipsuse=1;
    if(ips==4)
      ipsuse=4;
    if(ibr<0)
      ipsuse=2;
    auto_2p_branch(ipsuse);
    /* auto_2p_limit(ips); */
    return;
  }
  redraw_auto_menus();
}


/*  RUN AUTO HERE */
/*  these are for setting the parameters to run for different choices    */

/*  Just a short recall of the AUTO parameters
   NBC = 0 unless it really is a BVP problem (not periodics or heteroclinics)
   NICP = 1 for 1 parameter and 2 fro 2 parameter and the rest will 
            be taken care of in AUTO  and I think 2 for hetero?
   ILP = 1 (0) detection (no) of folds usually 1
   ISP = 2  detect all special points! but I think maybe set to 0, 1 for 
            BVP I think 
            for 2 parameter continuation ?
   ISW = -1 branch switching 1 is for normal 2 for two parameter of folds, tori,HB, PD!!

   IPS   1 - std for steady states of ODEs
         -1 maps
         2 periodic orbits
         4 BVP  (set NBC=NODE)
         9 Homoclinic
         
   
for example   2 P continuation of HB
              IPS=1 ILP=1 NICP=2 ISP=0 ISW=2 
BVP problem   IPS=4, NICP=1 NBC=NODE ISP=1 ISW=1 ILP=1

discrete dynamical system with two par of Hopf
first IPS=-1 ISP=ISW=1  then 
NICP=2, ISW=2 at Hopf




*/   

/* Start a new point for bifurcation diagram   */

void auto_start_diff_ss()
{
  TypeOfCalc=EQ1;
  Auto.ips=1;
  if(METHOD==DISCRETE)Auto.ips=-1;
  Auto.irs=0;
  Auto.itp=0;
  Auto.ilp=1;
  Auto.isw=1;
  Auto.isp=1;
    if(SuppressBP==1) Auto.isp=0;
  Auto.nfpar=1;
  AutoTwoParam=0;
  auto_prepare_equilibrium();
  do_auto(NO_OPEN_3,APPEND,Auto.itp);
}

void auto_start_at_bvp()
{
  int opn=NO_OPEN_3,cls=OVERWRITE;
 compile_bvp();
  if(BVP_FLAG==0)
    return; 
  TypeOfCalc=BV1;
 Auto.ips=4;
  Auto.irs=0;
  Auto.itp=0;
  Auto.ilp=1;
  Auto.isw=1;

  Auto.isp=2;
  if(SuppressBP==1) Auto.isp=0;
    
  Auto.nfpar=1;
  AutoTwoParam=0;
  NewPeriodFlag=2;
  do_auto(opn,cls,Auto.itp);
}


/* The orbit that AUTO starts from is the stored one, all of it taken as one period.  So, unless @ autoperiodic=0 says not, the period and the orbit are
   found first as (I)nitialconds (P)eriodic finds them, and one period from the maximum is integrated (as (G)o does): the stored orbit is then one closed
   cycle.  If that cannot be done (periodic_ic.c says why, in the terminal) the stored orbit is used as it is, as it was before. */
int AutoPeriodicPrep=1;
extern int periodic_ic_for_auto(void);
extern double TEND;

static void auto_prepare_orbit(void)
{
  if(!AutoPeriodicPrep)return;
  if(periodic_ic_for_auto()==0)return;
  do_init_data(M_IG);                       /* integrates the period from the maximum, and stores it */
  printf("AUTO: periodic start: period T=%.10g found from the last cycle; the stored orbit is now that one period, starting at the maximum\n",TEND);
  fflush(stdout);
}

void auto_start_at_per()
{
  auto_start_at_per_ex(OVERWRITE);
}

static void auto_start_at_per_ex(int cls)
{
  int opn=NO_OPEN_3;
  
  auto_prepare_orbit();
  TypeOfCalc=PE1;
  Auto.ips=2;
  Auto.irs=0;
  Auto.itp=0;
  Auto.ilp=1;
  Auto.isw=1;

  Auto.isp=2;
    if(SuppressBP==1) Auto.isp=0;
  Auto.nfpar=1;
  AutoTwoParam=0;
  NewPeriodFlag=1;
  do_auto(opn,cls,Auto.itp);
}


  
void auto_new_ss()
{
  int ans;
  int opn=NO_OPEN_3,cls=OVERWRITE;
  NewPeriodFlag=0;

  if(NBifs>1){
    ans=reset_auto();
   /* if(ans==0){
      opn=OPEN_3;
      cls=APPEND;
    } */
  }
      TypeOfCalc=EQ1;
  Auto.ips=1;
  Auto.irs=0;
  Auto.itp=0;
  Auto.ilp=1;
  Auto.isw=1;
  Auto.isp=1;
      if(SuppressBP==1) Auto.isp=0;;
  Auto.nfpar=1;
   AutoTwoParam=0;
  auto_prepare_equilibrium();
  do_auto(opn,cls,Auto.itp);
}


void auto_new_discrete()
{
  int ans;
  int opn=NO_OPEN_3,cls=OVERWRITE;
  NewPeriodFlag=0;
  if(NBifs>1){
    ans=reset_auto();
   /* if(ans==0){
      opn=OPEN_3;
      cls=APPEND;
    } */
  }
  TypeOfCalc=DI1;
  Auto.ips=-1;
  Auto.irs=0;
  Auto.itp=0;
  Auto.ilp=1;
  Auto.isw=1;
  Auto.isp=1;
    if(SuppressBP==1) Auto.isp=0;
  Auto.nfpar=1;
   AutoTwoParam=0; 
  do_auto(opn,cls,Auto.itp);
}
 
void auto_extend_ss()
{

  /*Prevent crash on hopf of infinite period. here
  
  Typical abort message after crash is currently something like:
  
  fmt: read unexpected character
  apparent state: unit 3 named ~/fort.3
  last format: (4x,1p7e18.10)
  lately reading sequential formatted external IO
  
  */
  
  if (isinf(grabpt.per))
  {
  	respond_box("OK","Can't continue infinite period Hopf!");
  	return;
  } 
  
      TypeOfCalc=EQ1;
  Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;
  Auto.nfpar=grabpt.nfpar;
  Auto.ilp=1;
  Auto.isw=1;
  Auto.ips=1;
  if(METHOD==DISCRETE)
    Auto.ips=-1;
  Auto.isp=1;
    if(SuppressBP==1) Auto.isp=0;
    
  AutoTwoParam=0;
  do_auto(OPEN_3,APPEND,Auto.itp);
}

int get_homo_info(int flg,int *nun,int *nst,double *ul, double *ur)
{
  char **s;
  char v[100][MAX_LEN_SBOX];
  int n=2+2*NODE;
  int i;
  int flag=0;
  s=(char **)malloc(n *sizeof(char *));
  for(i=0;i<n;i++){
   s[i]=(char *)malloc(100);

  }
  sprintf(s[0],"dim unstable");
  sprintf(v[0],"%d",*nun);
  sprintf(s[NODE+1],"dim stable");
  sprintf(v[NODE+1],"%d",*nst);
  for(i=0;i<NODE;i++){
    sprintf(s[i+1],"%s_L",uvar_names[i]);
    sprintf(v[i+1],"%g",ul[i]);
    sprintf(s[i+2+NODE],"%s_R",uvar_names[i]);
    sprintf(v[i+2+NODE],"%g",ur[i]);
  }
 
  flag=do_string_box(n,n/2,2,"Homoclinic info",s,v,16); 
  if(flag!=0){
    *nun=atoi(v[0]);
    *nst=atoi(v[NODE+1]);
    for(i=0;i<NODE;i++){
      ul[i]=atof(v[i+1]);
      if(HomoFlag==2)
	ur[i]=atof(v[i+2+NODE]);
    }
  }
  for(i=0;i<n;i++){
    free(s[i]);

  }
  free(s);

  return flag;
}

void three_parameter_homoclinic()
{
Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;

      TypeOfCalc=HO2;
  AutoTwoParam=HO2;
  NewPeriodFlag=1;
  Auto.ips=9;

  Auto.nfpar=3;
  Auto.ilp=0;
  Auto.isw=1;
  Auto.isp=0;
  Auto.nbc=0;
  
  if(HomoFlag==1)
    xAuto.iequib=1;
  if(HomoFlag==2)
    xAuto.iequib=-2;

  
  
  do_auto(OPEN_3,APPEND,Auto.itp);


  
}





void auto_extend_homoclinic()
{
   Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;

      TypeOfCalc=HO2;
  AutoTwoParam=HO2;
  NewPeriodFlag=1;
  Auto.ips=9;

  Auto.nfpar=2;
  Auto.ilp=1;
  Auto.isw=1;
  Auto.isp=0;
  Auto.nbc=0;
  
  if(HomoFlag==1)
    xAuto.iequib=1;
  if(HomoFlag==2)
    xAuto.iequib=-2;

  
  
  do_auto(OPEN_3,APPEND,Auto.itp);


  
}



    
void auto_start_at_homoclinic()
{
  int opn=NO_OPEN_3,cls=OVERWRITE;
  int flag;
  Auto.irs=0;
  Auto.itp=0;
    TypeOfCalc=HO2;


  AutoTwoParam=HO2;
  NewPeriodFlag=1;
  Auto.ips=9;

  Auto.nfpar=2;
  Auto.ilp=1; /* maybe 1 someday also in extend homo, but for now, no 3 param allowed    */
  Auto.isw=1;
  Auto.isp=0;
  Auto.nbc=0;
  
  if(HomoFlag==1){
    xAuto.iequib=1;
    find_best_homo_shift(NODE);
  }
  if(HomoFlag==2)
    xAuto.iequib=-2;
  flag=get_homo_info(HomoFlag,&xAuto.nunstab,&xAuto.nstab,homo_l,homo_r);
  if(flag>0)do_auto(opn,cls,Auto.itp);

  
}
    
void auto_new_per() /* same for extending periodic  */
{
  blrtn.torper=grabpt.torper;
  
  /*Prevent crash on hopf of infinite period. here
  
  Typical abort message after crash is currently something like:
  
  fmt: read unexpected character
  apparent state: unit 3 named ~/fort.3
  last format: (4x,1p7e18.10)
  lately reading sequential formatted external IO
  
  */
  
  if (isinf(grabpt.per))
  {
  	respond_box("OK","Can't continue infinite period Hopf.");
  	return;
  } 	
      TypeOfCalc=PE1;
  Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;
  /* Auto.nfpar=grabpt.nfpar; */
  Auto.nfpar=1;
  Auto.ilp=1;
  Auto.isw=1; /* -1 */
  Auto.isp=2;
    if(SuppressBP==1) Auto.isp=0;
  Auto.ips=2;
    AutoTwoParam=0;
  do_auto(OPEN_3,APPEND,Auto.itp);
}

void auto_extend_bvp() /* extending bvp */
{
      TypeOfCalc=BV1;
  Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;
  Auto.nfpar=grabpt.nfpar;
  Auto.ilp=1;
  Auto.isw=1;
  Auto.isp=2;
    if(SuppressBP==1) Auto.isp=0;
  Auto.ips=4;
    AutoTwoParam=0;
  do_auto(OPEN_3,APPEND,Auto.itp);
}



void auto_switch_per()
{
      TypeOfCalc=PE1;
  blrtn.torper=grabpt.torper;
  Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;
  Auto.nfpar=1; /*grabpt.nfpar;*/
  Auto.ilp=1;
  Auto.isw=-1;
  Auto.isp=2;
    if(SuppressBP==1) Auto.isp=0;
  Auto.ips=2;
  AutoTwoParam=0;
  do_auto(OPEN_3,APPEND,Auto.itp);
}

void auto_switch_bvp()
{
     TypeOfCalc=BV1;
  Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;
  Auto.nfpar=grabpt.nfpar;
  Auto.ilp=1;
  Auto.isw=-1;
  Auto.isp=2;
    if(SuppressBP==1) Auto.isp=0;
  Auto.ips=4;
  AutoTwoParam=0;
  do_auto(OPEN_3,APPEND,Auto.itp);
}

void auto_switch_ss()
{

      TypeOfCalc=EQ1;
  Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;
  Auto.nfpar=grabpt.nfpar;
  Auto.ilp=1;
  Auto.isw=-1;
  Auto.isp=1;
    if(SuppressBP==1) Auto.isp=0;
  Auto.ips=1;
  if(METHOD==DISCRETE)
    Auto.ips=-1;
  AutoTwoParam=0;
  do_auto(OPEN_3,APPEND,Auto.itp);
}

void auto_2p_limit(ips)
     int ips;
{
  int ipsuse=1;
  int itp1,itp2;
  blrtn.torper=grabpt.torper;
  Auto.irs=grabpt.lab;
  itp1=(grabpt.itp)%10;
  itp2=abs(grabpt.itp)/10;
  Auto.itp=grabpt.itp;
  Auto.nfpar=2;
  Auto.ilp=0; /* was 1 */
  Auto.isw=2;
  Auto.isp=0; /* was 2 */
  /* fix ips now */
  if(ips==4)
    ipsuse=4;
  else {
    if((itp1==5)||(itp2==5))
      ipsuse=2;
  }

  
  Auto.ips=ipsuse;
  AutoTwoParam=LPP2;
  if(ipsuse==1){
    TypeOfCalc=LPE2;
    AutoTwoParam=LPE2;
  }
  else{
    TypeOfCalc=LPP2;
    AutoTwoParam=LPP2;
  }
  /* printf("ips=%d  itp=%d \n",Auto.ips,Auto.itp); */
  /* plintf(" IPS = %d \n",ips); */
  do_auto(OPEN_3,APPEND,Auto.itp);
}

void auto_twopar_double()
{

  blrtn.torper=grabpt.torper;
  Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;
  Auto.nfpar=2;
  AutoTwoParam=PD2;
  TypeOfCalc=PD2;
  Auto.ips=2;
  Auto.ilp=0;
  Auto.isw=2;
  Auto.isp=0;
  do_auto(OPEN_3,APPEND,Auto.itp);
}

void auto_torus()
{
  blrtn.torper=grabpt.torper;
  Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;
  Auto.nfpar=2;
  AutoTwoParam=TR2;
  TypeOfCalc=TR2;
  Auto.ips=2;
  Auto.ilp=0;
  Auto.isw=2;
  Auto.isp=0;
  do_auto(OPEN_3,APPEND,Auto.itp);
}

void auto_2p_branch(ips)
     int ips;
{
 int ipsuse=1;
  int itp1,itp2; 
 blrtn.torper=grabpt.torper;
  Auto.irs=grabpt.lab;
  itp1=(grabpt.itp)%10;
  itp2=abs(grabpt.itp)/10;
  Auto.itp=grabpt.itp;
  Auto.nfpar=2;
  Auto.ilp=0; /* was 1 */
  Auto.isw=2;
  Auto.isp=0; /* was 2 */
  if(ips==4)
    ipsuse=4;
  else {
    if((itp1==6)||(itp2==6))
      ipsuse=2;
  }

  
  Auto.ips=ipsuse;
  if(METHOD==DISCRETE)
    Auto.ips=-1;
  AutoTwoParam=BR2;
      TypeOfCalc=BR2;
  do_auto(OPEN_3,APPEND,Auto.itp);
}

    
void auto_2p_fixper()
{
  Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;
  Auto.nfpar=2;
  Auto.ilp=1; /* was1 */
  Auto.isw=1;
  Auto.isp=0;
  Auto.ips=2;
  AutoTwoParam=FP2;
  TypeOfCalc=FP2;
  do_auto(OPEN_3,APPEND,Auto.itp);
}

void auto_2p_hopf()
{

  /*Prevent crash on hopf of infinite period. here
  
  Typical abort message after crash is currently something like:
  
  fmt: read unexpected character
  apparent state: unit 3 named ~/fort.3
  last format: (4x,1p7e18.10)
  lately reading sequential formatted external IO
  
  */
  
  if (isinf(grabpt.per))
  {
  	respond_box("OK","Can't continue infinite period Hopf.");
  	return;
  } 
  
  Auto.irs=grabpt.lab;
  Auto.itp=grabpt.itp;
  Auto.nfpar=2;
  Auto.ilp=0; /* was 1 */
  Auto.isw=2;
  Auto.isp=0;
  Auto.ips=1;
  if(METHOD==DISCRETE)
    Auto.ips=-1;
  AutoTwoParam=HB2;
    TypeOfCalc=HB2;
  do_auto(OPEN_3,APPEND,Auto.itp);
}

void auto_period_double()
{

 blrtn.torper=grabpt.torper;
  Auto.ntst=2*Auto.ntst;
  Auto.irs=grabpt.lab;
  Auto.nfpar=1; /* grabpt.nfpar; */

  Auto.itp=grabpt.itp;
  Auto.ilp=1;
  Auto.isw=-1;
  TypeOfCalc=PE1;
  Auto.isp=2;
    if(SuppressBP==1) Auto.isp=0;
  Auto.ips=2;
  AutoTwoParam=0;
  do_auto(OPEN_3,APPEND,Auto.itp);
}


/**********   END RUN AUTO *********************/

void auto_err(s)
     char *s;
{
  respond_box("OK",s);
}

void load_auto_orbit()
{
  load_auto_orbitx(grabpt.ibr,grabpt.flag,grabpt.lab,grabpt.per);
}
  void load_auto_orbitx(int ibr,int flag, int lab, double per)
{
  FILE *fp;
  double *x;
  int i,j,nstor;
  double u[NAUTO],t;
  double period;
  char string[256];
  int nrow,ndim,label,flg;
  /* printf("Loading orbit ibr=%d ips=%d flag=%d\n",grabpt.ibr,Auto.ips, grabpt.flag);  */
   
  if((ibr>0&&(Auto.ips!=4)&&(Auto.ips!=3)&&(Auto.ips!=9))||flag==0)return; 
   /* either nothing grabbed or just a fixed point and that is already loaded */
  if(ibr<0&&DelayFlag){
    /* periodic orbits of a delay equation are not in AUTO's file (labels would point to other
       orbits): the delay periodic orbit solver keeps its own copies */
    double *ts=NULL,*us=NULL;
    int nr=0;
    if(!dde_po_get_orbit(ibr,lab,per,MAXSTOR-1,&nr,&ts,&us)){
      auto_err("The orbit of this point is not stored (delay periodic orbits are kept for the current session only)");
      return;
    }
    x=&MyData[0];
    for(i=0;i<nr;i++){
      storage[0][i]=ts[i]*per;
      for(j=0;j<NODE;j++){
	storage[j+1][i]=us[i*NODE+j];
	x[j]=us[i*NODE+j];
      }
      extra(x,(double)storage[0][i],NODE,NEQ);
      for(j=NODE;j<NEQ;j++)storage[j+1][i]=(float)x[j];
    }
    storind=nr;
    refresh_browser(nr);
    if(load_all_labeled_orbits==2)clr_all_scrns();
    drw_all_scrns();
    free(ts);free(us);
    return;
  }
  sprintf(string,"%s.s",this_auto_file);
  fp=fopen(string,"r");
  if(fp==NULL){
    auto_err("No such file");
    return;
  }
  label=lab;
  period=per;
  flg=move_to_label(label,&nrow,&ndim,fp);
  nstor=ndim;
  if(ndim>NODE)nstor=NODE;
  if(flg==0){
    printf("Could not find label %d in file %s \n",label,string);
    auto_err("Cant find labeled pt");
    fclose(fp);
    return;
  }
  x=&MyData[0];
  for(i=0;i<nrow;i++){
    get_a_row(u,&t,ndim,fp);
    if(Auto.ips!=4) 
      storage[0][i]=t*period;
    else
      storage[0][i]=t;
      
    
    for(j=0;j<nstor;j++){
      storage[j+1][i]=u[j];
      x[j]=u[j];
    }
    extra(x,(double)storage[0][i],nstor,NEQ);
    for(j=nstor;j<NEQ;j++)
      storage[j+1][i]=(float)x[j];
  }
  storind=nrow;
  refresh_browser(nrow);
  /* insert auxiliary stuff here */
  if(load_all_labeled_orbits==2)clr_all_scrns();
  drw_all_scrns();
  fclose(fp);
}


     

void save_auto()
{

  int ok;
  FILE *fp;
  /*char filename[256];*/
  char filename[XPP_MAX_NAME];
  int status;
  /* XGetInputFocus(display,&w,&rev); */
  
  sprintf(filename,"%s.auto",basename(this_auto_file));
  /* status=get_dialog("Save Auto","Filename",filename,"OK","Cancel",60);
  XSetInputFocus(display,w,rev,CurrentTime);
  */
  status=file_selector("Save Auto",filename,"*.auto");
  if(status==0)return;
  open_write_file(&fp,filename,&ok);
  if(!ok)return;
  save_auto_numerics(fp);
  save_auto_graph(fp);
  status=save_diagram(fp,NODE);
  if(status!=1){
    fclose(fp);
    return;
  }
  save_q_file(fp);
  fclose(fp);
}
 
void save_auto_numerics(fp)
     FILE *fp;
{
  int i;
 fprintf(fp,"%d ",NAutoPar);
 for(i=0;i<NAutoPar;i++)
   fprintf(fp,"%d ",AutoPar[i]);
  fprintf(fp,"%d\n",NAutoUzr);
  for(i=0;i<9;i++)
    fprintf(fp,"%.17g %d\n",outperiod[i],UzrPar[i]);
 fprintf(fp,"%d %d %d \n",Auto.ntst,Auto.nmx,Auto.npr);
 fprintf(fp,"%.17g %.17g %.17g \n",Auto.ds,Auto.dsmin,Auto.dsmax);
 fprintf(fp,"%.17g %.17g %.17g %.17g\n",Auto.rl0,Auto.rl1,Auto.a0,Auto.a1);
 fprintf(fp,"%d %d %d %d %d %d %d\n",aauto.iad,aauto.mxbf,aauto.iid,aauto.itmx,aauto.itnw,aauto.nwtn,aauto.iads);
}


void load_auto_numerics(fp)
     FILE *fp;
{
 int i,in;
 fscanf(fp,"%d ",&NAutoPar);
 for(i=0;i<NAutoPar;i++){
   fscanf(fp,"%d ",&AutoPar[i]);
   in=get_param_index(upar_names[AutoPar[i]]);
   Auto_index_to_array[i]=in;
 }
 fscanf(fp,"%d ",&NAutoUzr);
  for(i=0;i<9;i++){
    Auto.nper=NAutoUzr;
    fscanf(fp,"%lg %d\n",&outperiod[i],&UzrPar[i]);
    Auto.period[i]=outperiod[i];
    Auto.uzrpar[i]=UzrPar[i];
    /*    printf("%g %d\n",Auto.period[i],Auto.uzrpar[i]); */
  }
 
 fscanf(fp,"%d %d %d \n",&Auto.ntst,&Auto.nmx,&Auto.npr);
 fscanf(fp,"%lg %lg %lg \n",&Auto.ds,&Auto.dsmin,&Auto.dsmax);
 fscanf(fp,"%lg %lg %lg %lg\n",&Auto.rl0,&Auto.rl1,&Auto.a0,&Auto.a1);
 fscanf(fp,"%d %d %d %d %d %d %d\n",&aauto.iad,&aauto.mxbf,&aauto.iid,&aauto.itmx,&aauto.itnw,&aauto.nwtn,&aauto.iads);
}

void save_auto_graph(fp)
     FILE *fp;
{
  fprintf(fp,"%.17g %.17g %.17g %.17g %d %d \n",Auto.xmin,Auto.ymin,Auto.xmax,Auto.ymax,
	Auto.var,Auto.plot);
}

void load_auto_graph(fp)
     FILE *fp;
{
  fscanf(fp,"%lg %lg %lg %lg %d %d \n",&Auto.xmin,&Auto.ymin,&Auto.xmax,&Auto.ymax,
	&Auto.var,&Auto.plot);
}
  
void save_q_file(fp)  /* I am keeping the name q_file even though they are s_files */
     FILE *fp;
{
  char string[500];
  FILE *fq;
  sprintf(string,"%s.s",this_auto_file);
  fq=fopen(string,"r");
  if(fq==NULL){
    auto_err("Couldnt open s-file");
    return;
  }
  while(!feof(fq)){
    fgets(string,500,fq);
    fputs(string,fp);
    /* break; */
  }
  fclose(fq);
}

void make_q_file(fp)
     FILE *fp;
{
  char string[500];
  FILE *fq;
  sprintf(string,"%s.s",this_auto_file);
  fq=fopen(string,"w");

  if(fq==NULL){
    auto_err("Couldnt open s-file");
    return;
  }
  
  while(!feof(fp)){
    fgets(string,500,fp);
    if(!noinfo(string)){
      fputs(string,fq);
    }
  }
  fclose(fq);
}
  
int noinfo(s)  /* get rid of any blank lines  */
     char *s;
{
  int n=strlen(s);
  int i;
  if(n==0)return(1);
  for(i=0;i<n;i++){
    if(!isspace(s[i]))return(0);
  }
  return(1);
}

/* A saved diagram does not say which two parameters its two-parameter plot used, but every point of a
   two-parameter curve records them (icp1, icp2) in its own entry.  So nothing has to be added to the file, which
   other programs also read.  Use those of the last such point, that is, of the latest run. */
/* The same for a view of one parameter.  The file keeps the window, the variable and the type of plot, but not the main parameter; each point has it
   (icp1).  If the diagram that was loaded would not show a single point with the main parameter that is set now (it was computed in another one),
   take the main parameter of the latest point of one parameter. */
static void infer_one_par_axis(void)
{
  DIAGRAM *d=bifd,*last=NULL;
  if(Auto.plot==P_P||bifd==NULL)return;
  if(auto_count_drawn()>0)return;
  while(d!=NULL){
    if(d->flag2==0&&d->nfpar==1)last=d;
    d=d->next;
  }
  if(last!=NULL)Auto.icp1=last->icp1;
}

static void infer_two_par_axes(void)
{
  DIAGRAM *d=bifd,*last=NULL;
  while(d!=NULL){
    if(d->nfpar==2&&d->flag2>0&&d->icp1!=d->icp2)last=d;
    d=d->next;
  }
  if(last!=NULL&&Auto.plot==P_P){
    Auto.icp1=last->icp1;
    Auto.icp2=last->icp2;
  }
}

void load_auto()
{

  int ok;
  FILE *fp;
  /*char filename[256];*/
  char filename[XPP_MAX_NAME];
  int status;
  if(NBifs>1){
    ok=reset_auto();
    if(ok==0)return;
  }

  sprintf(filename,"%s.auto",basename(this_auto_file));
 
  status=file_selector("Load Auto",filename,"*.auto");
  if(status==0)return;
  fp=fopen(filename,"r");
  if(fp==NULL){
    auto_err("Cannot open file");
    return;
  }
  
  load_auto_numerics(fp);
  load_auto_graph(fp);
  status=load_diagram(fp,NODE);
  if(status!=1){
    fclose(fp);
    return;
  }
  make_q_file(fp);
  fclose(fp);
  infer_two_par_axes();
  infer_one_par_axis();
  classify_cycle_ends();
  if(Auto.exist)redraw_diagram();
}

int move_to_label(mylab,nrow,ndim,fp)
     int *nrow,*ndim;
     int mylab;
     FILE *fp;
{
  int ibr,ntot,itp,lab,nfpar,isw,ntpl,nar,nskip;
  int i;
  char line[MAXLINELENGTH];
  while(1){
    fgets(line,MAXLINELENGTH,fp);
    sscanf(line,"%d%d %d %d %d %d %d %d %d",
	   &ibr,&ntot,&itp,&lab,&nfpar,&isw,&ntpl,&nar,&nskip);
    if(mylab==lab){
      *nrow=ntpl;
      *ndim=nar-1;
      return(1);
    }
    for(i=0;i<nskip;i++)
      fgets(line,MAXLINELENGTH,fp);
    if(feof(fp))break;
  }
  return(0);
}

void get_a_row(u,t,n,fp)
  double *u,*t;
 int n;
 FILE *fp;
 {
   int i;
   fscanf(fp,"%lg ",t);
   for(i=0;i<n;i++)
     fscanf(fp,"%lg ",&u[i]);
 }



void auto_file()
{
 
  static char *m[]={"Import orbit","Save diagram","Load diagram","Postscript","SVG",
		    "Reset diagram","Clear grab","Write pts","All info","init Data","Toggle redraw","auto raNge","sElect 2par pt","draw laBled","lOad branch","codiM-2 table","Grab table"};
  static  char key[]="islpvrcwadtnebomg";
  char ch;
  ch=(char)auto_pop_up_list("File",m,key,17,17,0,10,10,afile_hint,
		       Auto.hinttxt);
  if(ch=='m'){
    codim2_open();
    return;
  }
  if(ch=='g'){
    sptable_open();
    return;
  }
  if(ch=='i'){
    load_auto_orbit();
    return;
  }
  if(ch=='s'){
    save_auto();
    return;
  }
  if(ch=='l'){
    load_auto();
    return;
  }
  if(ch=='r'){
    reset_auto();
  }
  if(ch=='c'){
    grabpt.flag=0;
  }
  if(ch=='p'){
    NoBreakLine=1;
    post_auto();
    NoBreakLine=0;
  }
  if(ch=='v'){
    NoBreakLine=1;
    svg_auto();
    NoBreakLine=0;
  }
  if(ch=='w'){
    write_pts();
  }
  if(ch=='a'){
    write_info_out();
  }
  if(ch=='d'){
    write_init_data_file();
  }
  if(ch=='t'){
    AutoRedrawFlag=1-AutoRedrawFlag;
    if(AutoRedrawFlag==1)err_msg("Redraw is ON");
    else err_msg("Redraw is OFF");
  }
  if(ch=='o'){
    if(mark_flag<2)
      err_msg("Mark a branch first using S and E");
    else
      load_browser_with_branch(mark_ibrs,mark_ipts,mark_ipte);
	}	
  if(ch=='n'){
    if(mark_flag<2) 
      err_msg("Mark a branch first using S and E");
    else
      do_auto_range();
  }
  if(ch=='e'){
    if(Auto.plot!=P_P){
      err_msg("Must be in 2 parameter plot");
      return;
    }
    setautopoint();

  }
  if(ch=='b'){
    if(load_all_labeled_orbits==0){
      load_all_labeled_orbits=1;
      err_msg("Draw orbits - no erase");
      return;
    }
     if(load_all_labeled_orbits==1){
      load_all_labeled_orbits=2;
      err_msg("Draw orbits - erase first");
      return;
    }
      if(load_all_labeled_orbits==2){
      load_all_labeled_orbits=0;
      err_msg("Draw orbits off");
      return;
    }
  }
    


}











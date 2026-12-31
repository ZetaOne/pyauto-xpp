#include "calc.h"
#include "mykeydef.h"

#include "ggets.h"
#include "pop_list.h"
#include "init_conds.h"
/* #include <stdlib.h> /* pyauto-xpp: was stdfix.h */
#include <stdlib.h> /* pyauto-xpp: was stdfix.h */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <X11/keysymdef.h>
#include "xpplim.h"
#define PARAM 1
#define IC 2
#include "browse.h"

#include "parserslow.h"

extern int NCON,NSYM,NCON_START,NSYM_START;


extern Display *display;
extern int screen;
extern GC gc, small_gc;
extern int DCURX,DCURXs,DCURY,DCURYs,CURY_OFFs,CURY_OFF;


#define MYMASK  (ButtonPressMask 	|\
		KeyPressMask		|\
		ExposureMask		|\
		StructureNotifyMask	|\
		LeaveWindowMask		|\
		EnterWindowMask)

#define SIMPMASK (ButtonPressMask |\
		  KeyPressMask	  |\
		  ExposureMask    |\
                  StructureNotifyMask)




double calculate(/* char * */);
double evaluate();
extern double last_ic[MAXODE];

struct {
  Window base,quit,answer;
  double last_val;
  int use;
} my_calc;

/* The last number that do_calc worked out, whether in the calculator or from a %formula typed in a field of a dialog.  A formula can use it as ans. */
static double calc_last=0.0;

/* The formulas that were typed, for the Up and Down arrows: the last CALC_HIST_N of them, kept while XPP runs (like the last result). */
#define CALC_HIST_N 50
static char calc_hist[CALC_HIST_N][80];
static int calc_nhist=0;       /* how many there are */
static int calc_hpos=0;        /* the one on the command line now; calc_nhist is the line that is being typed */
static char calc_saved[80];    /* what was being typed when the Up arrow was first pressed */

/* put a formula (without its leading blanks) at the end of the history, unless it is empty or the same as the last one */
static void calc_hist_add(const char *f)
{
  const char *p=f;
  int n;
  while(*p==' ')p++;
  if(*p==0)return;
  if(calc_nhist>0&&strcmp(calc_hist[calc_nhist-1],p)==0)return;
  if(calc_nhist==CALC_HIST_N){
    for(n=1;n<CALC_HIST_N;n++)strcpy(calc_hist[n-1],calc_hist[n]);
    calc_nhist--;
  }
  snprintf(calc_hist[calc_nhist],80,"%s",p);
  calc_nhist++;
}

static int calc_is_name_char(char c)
{
  return (c>='0'&&c<='9')||(c>='a'&&c<='z')||(c>='A'&&c<='Z')||c=='_'||c=='.';
}

/* Copy the formula, putting the last result, in parentheses, in place of each ans that stands alone (any case).  If the model has a name ans of its own
   that one is used, and nothing is changed; the same if there is no last result that can be written as a number. */
static void calc_subst_ans(const char *in,char *out,int n)
{
  int i=0,o=0,idx=-1;
  char num[48];
  find_name("ans",&idx);
  snprintf(num,sizeof(num),"(%.16g)",calc_last);
  if(idx>=0||!(calc_last==calc_last)||calc_last>1.e300||calc_last<-1.e300){   /* a name of the model, or nan or inf */
    snprintf(out,n,"%s",in);
    return;
  }
  while(in[i]&&o<n-1){
    if((in[i]=='a'||in[i]=='A')&&(in[i+1]=='n'||in[i+1]=='N')&&(in[i+2]=='s'||in[i+2]=='S')
       &&!calc_is_name_char(in[i+3])&&(i==0||!calc_is_name_char(in[i-1]))){
      int k;
      for(k=0;num[k]&&o<n-1;k++)out[o++]=num[k];
      i+=3;
    }
    else out[o++]=in[i++];
  }
  out[o]=0;
}




void draw_calc(w)
Window w;
{
 char bob[100];
 if(w==my_calc.answer){
 XClearWindow(display,w);
 sprintf(bob,"%.16g",my_calc.last_val);
 XDrawString(display,w,small_gc,0,CURY_OFFs,bob,strlen(bob));
 return;
}
 if(w==my_calc.quit){
   XDrawString(display,w,small_gc,0,CURY_OFFs,"Close",5);
   return;
 }
}

void make_calc(z)
double z;

{
 int width,height;
 static char *name[]={"Answer"};
 Window base;
 XTextProperty winname;
 XSizeHints size_hints;
 my_calc.last_val=z;

 if(my_calc.use==0){
 width=20+24*DCURXs;
 height=4*DCURYs;
 base=make_plain_window(RootWindow(display,screen),0,0,width,height,4);
 my_calc.base=base;
   XStringListToTextProperty(name,1,&winname);
 size_hints.flags=PPosition|PSize|PMinSize|PMaxSize;
 size_hints.x=0;
 size_hints.y=0;
 size_hints.width=width;
 size_hints.height=height;
 size_hints.min_width=width;
 size_hints.min_height=height;
 size_hints.max_width=width;
 size_hints.max_height=height;

 XSetWMProperties(display,base,&winname,&winname,
		   NULL,0,&size_hints,NULL,NULL);
 my_calc.answer=make_window(base,10,DCURYs/2,24*DCURXs,DCURYs,0);
 width=(width-4*DCURXs)/2;
 my_calc.quit=make_button(base,width,(int)(2.5*DCURYs),6*DCURXs,DCURYs,1);
 wm_register_close(base,my_calc.quit);
 XSelectInput(display,my_calc.quit,MYMASK);
 my_calc.use=1;
}
 draw_calc(my_calc.answer);
 XFlush(display);
}

void quit_calc()
{
 my_calc.use=0;
 XSelectInput(display,my_calc.quit,SIMPMASK);
 waitasec(ClickTime); 
 XDestroySubwindows(display,my_calc.base);
 XDestroyWindow(display,my_calc.base);
 clr_command();
}

void ini_calc_string(name,value,pos,col)
int *pos,*col;
char *name,*value;
{
 strcpy(value," ");
 snprintf(name,48,"Formula (ans=%.8g):",calc_last);
 *pos=strlen(value);
 *col=(*pos+strlen(name))*DCURX;
 clr_command();
 display_command(name,value,2,0);
}

void q_calc()
{
 char value[80],name[48];
 double z=calc_last;
 XEvent ev;
 int done=0,pos,col,flag;
 my_calc.use=0;
 make_calc(z);
 ini_calc_string(name,value,&pos,&col);
 while(1)
   {
   xpp_next_event(&ev);
   draw_calc(ev.xany.window);
   if(ev.type==ButtonPress)
     if(ev.xbutton.window==my_calc.quit)break;
    if(ev.type== EnterNotify&&ev.xcrossing.window==my_calc.quit)
	 XSetWindowBorderWidth(display,ev.xcrossing.window,2);

	if(ev.type==LeaveNotify&&ev.xcrossing.window==my_calc.quit)
	XSetWindowBorderWidth(display,ev.xcrossing.window,1);   
    if(ev.type==KeyPress){
      int key=get_key_press(&ev);
      if(key==UP||key==DOWN){
	int moved=0;
	if(key==UP&&calc_hpos>0){
	  if(calc_hpos==calc_nhist)snprintf(calc_saved,80,"%s",value);    /* what is being typed, to come back to with Down */
	  calc_hpos--;
	  snprintf(value,80," %s",calc_hist[calc_hpos]);
	  moved=1;
	}
	else if(key==DOWN&&calc_hpos<calc_nhist){
	  calc_hpos++;
	  if(calc_hpos==calc_nhist)snprintf(value,80,"%s",calc_saved);
	  else snprintf(value,80," %s",calc_hist[calc_hpos]);
	  moved=1;
	}
	if(moved){
	  pos=strlen(value);
	  col=(pos+strlen(name))*DCURX;
	  clr_command();
	  display_command(name,value,2,0);
	}
	continue;
      }
    }
    edit_command_string(ev,name,value,&done,&pos,&col);
    if(done==1){
      calc_hist_add(value);
      calc_hpos=calc_nhist;
      flag=do_calc(value,&z);
      if(flag!=-1){
	make_calc(z);
	ini_calc_string(name,value,&pos,&col);
      }
      else {                    /* it did not work: the formula stays, with the cursor at its end, to be fixed */
	pos=strlen(value);
	col=(pos+strlen(name))*DCURX;
	clr_command();
	display_command(name,value,2,0);
      }
      done=0;
    }
   if(done==-1)break;
 }
  quit_calc();              
 }


static int do_calc_raw(char *temp,double *z);

int do_calc(temp,z)
char *temp;
double *z;
{
 char expr[400];
 int flag;
 calc_subst_ans(temp,expr,sizeof(expr));
 flag=do_calc_raw(expr,z);
 if(flag!=-1&&strlen(expr)>0)calc_last=*z;
 return(flag);
}

static int do_calc_raw(temp,z)
char *temp;
double *z;
 {
 char val[100];
 int ok; 
 int i;
 double newz;
 if(strlen(temp)==0){
	*z=0.0;
	return(1);
	}
 if(has_eq(temp,val,&i))
 {
 
 
  newz=calculate(&temp[i],&ok);  /*  calculate quantity  */
 
  if(ok==0)return(-1);
  i=find_user_name(PARAM,val);
  if(i>-1){
    set_val(val,newz); /* a parameter set to value  */
    *z=newz;
    redraw_params();
  }
  else {
    i=find_user_name(IC,val);
    if(i<0){
      err_msg("No such name!");
      return(-1);
    }
    set_val(val,newz);

    last_ic[i]=newz;
    *z=newz;
    redraw_ics();
  }
    return(0);
}
	    
  newz=calculate(temp,&ok);
  if(ok==0)return(-1);
 *z=newz;
 return(1);
}


int has_eq(z, w, where)
 int *where;
 char *z,*w;
 {
  int i;
  for(i=0;i<strlen(z);i++)
   if(z[i]==':')break;
  if(i==strlen(z))return(0);
  strncpy(w,z,i);
  w[i]=0;
  *where=i+1;
  return(1);
 }


 double calculate(expr,ok)
 char *expr;
 int *ok;
 {
  int com[400],i;
  double z=0.0;
    if(add_expr(expr,com,&i)){
     err_msg("Illegal formula ..");
     *ok=0;
      goto bye;
   }
    /* fpr_command(com); */
  z=evaluate(com);
 *ok=1;
bye:
  /* plintf(" old=%d %d  new = %d %d \n",NCON,NSYM,NCON_START,NSYM_START);  */
  NCON=NCON_START;
  NSYM=NSYM_START;
  return(z);
 }










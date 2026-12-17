#include "my_ps.h"
#include "lunch-new.h"
#include "ggets.h"
#include "graphics.h"
#include "color.h"

/* #include <stdlib.h> /* pyauto-xpp: was stdfix.h */
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <stdarg.h>
#include <math.h>
#define MAXPSLINE 100

#define PS_XOFF 50
#define PS_YOFF 50
#define PS_XMAX 7200
#define PS_YMAX 5040

#define PS_VTIC (PS_YMAX/80)
#define PS_HTIC (PS_YMAX/80)

#define PS_SC (10)				/* scale is 1pt = 10 units */
/* #define	PS_LW (0.5*PS_SC) */		/* linewidth = 0.5 pts */
/* #define PS_FONTSIZE 14     */        /* default is 14 point characters */
#define PS_VCHAR (PS_FONTSIZE*PS_SC)		
#define PS_HCHAR (PS_FONTSIZE*PS_SC*6/10)

#define LEFT 0
#define RIGHT 2
#define CENTER 1
#define POINT_TYPES 8
extern int PointType;
extern int PointRadius;
extern int PS_Port;
extern int TextJustify;
extern int TextAngle;
int LastPtLine;
int NoBreakLine=0;
int PS_FONTSIZE=14;
double PS_LW=5;
char PS_FONT[100]="Times-Roman";
FILE *psfile;
/*Default is now with color*/
int PltFmtFlag,PSColorFlag=1;
int PSLines;
int LastPSX,LastPSY;
/* this header stuff was stolen from GNUPLOT I have added  filled circles
    and open circles for bifurcation diagrams I also use Times Roman
    since Courier is an ugly font!!  
*/

extern int Xup;
char *PS_header[]={
"/vpt2 vpt 2 mul def\n",
"/hpt2 hpt 2 mul def\n",
"/Romfnt {/Times-Roman findfont exch scalefont setfont} def ",
"/Symfnt {/Symbol findfont exch scalefont setfont} def ",
/* flush left show */
"/Lshow { currentpoint stroke moveto\n",
"  0 vshift rmoveto show } def\n", 
/* flush right show */
"/Rshow { currentpoint stroke moveto\n",
"  dup stringwidth pop neg vshift rmoveto show } def\n", 
/* centred show */
"/Cshow { currentpoint stroke moveto\n",
"  dup stringwidth pop -2 div vshift rmoveto show } def\n", 
/* Dash or Color Line */
"/DL { Color {setrgbcolor [] 0 setdash pop}\n",
" {pop pop pop 0 setdash} ifelse } def\n",
/* Border Lines */
"/BL { stroke xpplinewidth 2 mul setlinewidth } def\n",
/* Axes Lines */
"/AL { stroke xpplinewidth 2 div setlinewidth } def\n",
/* Plot Lines */
"/PL { stroke xpplinewidth setlinewidth } def\n",
/* Line Types */
"/LTb { BL [] 0 0 0 DL } def\n", /* border */
"/LTa { AL [1 dl 2 dl] 0 setdash 0 0 0 setrgbcolor } def\n", /* axes */
"/LT0 { PL [] 0 0 0 DL } def\n",
"/LT1 { PL [4 dl 2 dl] 1 0 0 DL } def\n",
"/LT2 { PL [2 dl 3 dl] .95 .4 0 DL } def\n",
"/LT3 { PL [1 dl 1.5 dl] 1 .65 0 DL } def\n",
"/LT4 { PL [5 dl 2 dl 1 dl 2 dl] 1 .8 0 DL } def\n",
"/LT5 { PL [4 dl 3 dl 1 dl 3 dl] .85 .85 0 DL } def\n",
"/LT6 { PL [2 dl 2 dl 2 dl 4 dl]  .6 .8 .2 DL } def\n",
"/LT7 { PL [2 dl 2 dl 2 dl 2 dl 2 dl 4 dl] 0 .9 0 DL } def\n",
"/LT8 { stroke 16. setlinewidth [] 0 .85 .85 DL } def\n", /* really fat line */
"/LT9 { stroke 16. setlinewidth [4 dl 2 dl] 0 0 1 DL } def\n",
"/LTc { stroke 16. setlinewidth [2 dl 3 dl] .62 .125 .93 DL } def\n",
"/M {moveto} def\n",
"/L {lineto} def\n",
"/R {rlineto} def\n",
"/P { stroke [] 0 setdash\n", /* Point */
"  currentlinewidth 2 div sub moveto\n",
"  0 currentlinewidth rlineto  stroke } def\n",
"/D { stroke [] 0 setdash  2 copy  vpt add moveto\n", /* Diamond */
"  hpt neg vpt neg rlineto  hpt vpt neg rlineto\n",
"  hpt vpt rlineto  hpt neg vpt rlineto  closepath  stroke\n",
"  P  } def\n",
"/A { stroke [] 0 setdash  vpt sub moveto  0 vpt2 rlineto\n", /* Plus (Add) */
"  currentpoint stroke moveto\n",
"  hpt neg vpt neg rmoveto  hpt2 0 rlineto stroke\n",
"  } def\n",
"/B { stroke [] 0 setdash  2 copy  exch hpt sub exch vpt add moveto\n", /* Box */
"  0 vpt2 neg rlineto  hpt2 0 rlineto  0 vpt2 rlineto\n",
"  hpt2 neg 0 rlineto  closepath  stroke\n",
"  P  } def\n",
"/C { stroke [] 0 setdash  exch hpt sub exch vpt add moveto\n", /* Cross */
"  hpt2 vpt2 neg rlineto  currentpoint  stroke  moveto\n",
"  hpt2 neg 0 rmoveto  hpt2 vpt2 rlineto stroke  } def\n",
"/T { stroke [] 0 setdash  2 copy  vpt 1.12 mul add moveto\n", /* Triangle */
"  hpt neg vpt -1.62 mul rlineto\n",
"  hpt 2 mul 0 rlineto\n",
"  hpt neg vpt 1.62 mul rlineto  closepath  stroke\n",
"  P  } def\n",
"/S { 2 copy A C} def\n", /* Star */
"/K { stroke [] 0 setdash vpt 0 360 arc stroke} def ", /* Circle */
"/F { stroke [] 0 setdash vpt 0 360 arc fill stroke } def ", /* Filled circle */ 
NULL
};

  
		   

/* =====================================================================================================================
   PDF output.  The drawing code writes Postscript through the ps_ functions of this file.  When the file name that is given to
   ps_init ends in .pdf, those functions write a PDF page instead; nothing else has to know.  The page has the same size and
   position as the Postscript file.  The text uses the standard PDF fonts (Times, Helvetica, Courier and Symbol), which are not
   stored in the file, and no compression is used, so the file can be read by any program.  The parameters are written as
   comments at the end of the page, as they are in a Postscript file.
   ===================================================================================================================== */
int PS_PDF=0;
static char *pdf_buf=NULL;
static size_t pdf_len=0,pdf_cap=0;
static int pdf_intext=0,pdf_inpath=0;
static double pdf_lw=5.0;
static int pdf_rise=0,pdf_vs=0;
static int pdf_widx=0;                   /* the row of pdf_widths of the font, or -1 for Courier */
static int pdf_pagew=0,pdf_pageh=0;      /* the size of the page in points */
static char pdf_basefont[40]="Times-Roman";

static const short pdf_widths[8][95]={
  /* Times-Roman */ {250,333,408,500,500,833,778,180,333,333,500,564,250,333,250,278,500,500,500,500,500,500,500,500,500,500,278,278,564,564,564,444,921,722,667,667,722,611,556,722,722,333,389,722,611,889,722,722,556,722,667,556,611,722,722,944,722,722,611,333,278,333,469,500,333,444,500,444,500,444,333,500,500,278,278,500,278,778,500,500,500,500,333,389,278,500,500,722,500,500,444,480,200,480,541},
  /* Times-Bold */ {250,333,555,500,500,1000,833,278,333,333,500,570,250,333,250,278,500,500,500,500,500,500,500,500,500,500,333,333,570,570,570,500,930,722,667,722,722,667,611,778,778,389,500,778,667,944,722,778,611,778,722,556,667,722,722,1000,722,722,667,333,278,333,581,500,333,500,556,444,556,444,333,500,556,278,333,556,278,833,556,500,556,556,444,389,333,556,500,722,500,500,444,394,220,394,520},
  /* Times-Italic */ {250,333,420,500,500,833,778,214,333,333,500,675,250,333,250,278,500,500,500,500,500,500,500,500,500,500,333,333,675,675,675,500,920,611,611,667,722,611,611,722,722,333,444,667,556,833,667,722,611,722,611,500,556,722,611,833,611,556,556,389,278,389,422,500,333,500,500,444,500,444,278,500,500,278,278,444,278,722,500,500,500,500,389,389,278,500,444,667,444,444,389,400,275,400,541},
  /* Times-BoldItalic */ {250,389,555,500,500,833,778,278,333,333,500,570,250,333,250,278,500,500,500,500,500,500,500,500,500,500,333,333,570,570,570,500,832,667,667,667,722,667,667,722,778,389,500,667,611,889,722,722,611,722,667,556,611,722,667,889,667,611,611,333,278,333,570,500,333,500,500,444,500,444,333,500,556,278,278,500,278,778,556,500,500,500,389,389,278,556,444,667,500,444,389,348,220,348,570},
  /* Helvetica */ {278,278,355,556,556,889,667,191,333,333,389,584,278,333,278,278,556,556,556,556,556,556,556,556,556,556,278,278,584,584,584,556,1015,667,667,722,722,667,611,778,722,278,500,667,556,833,722,778,667,778,722,667,611,722,667,944,667,667,611,278,278,278,469,556,333,556,556,500,556,556,278,556,556,222,222,500,222,833,556,556,556,556,333,500,278,556,500,722,500,500,500,334,260,334,584},
  /* Helvetica-Bold */ {278,333,474,556,556,889,722,238,333,333,389,584,278,333,278,278,556,556,556,556,556,556,556,556,556,556,333,333,584,584,584,611,975,722,722,722,722,667,611,778,722,278,556,722,611,833,722,778,667,778,722,667,611,722,667,944,667,667,611,333,278,333,584,556,333,556,611,556,611,556,333,611,611,278,278,556,278,889,611,611,611,611,389,556,333,611,556,778,556,556,500,389,280,389,584},
  /* Helvetica-Oblique */ {278,278,355,556,556,889,667,191,333,333,389,584,278,333,278,278,556,556,556,556,556,556,556,556,556,556,278,278,584,584,584,556,1015,667,667,722,722,667,611,778,722,278,500,667,556,833,722,778,667,778,722,667,611,722,667,944,667,667,611,278,278,278,469,556,333,556,556,500,556,556,278,556,556,222,222,500,222,833,556,556,556,556,333,500,278,556,500,722,500,500,500,334,260,334,584},
  /* Helvetica-BoldOblique */ {278,333,474,556,556,889,722,238,333,333,389,584,278,333,278,278,556,556,556,556,556,556,556,556,556,556,333,333,584,584,584,611,975,722,722,722,722,667,611,778,722,278,556,722,611,833,722,778,667,778,722,667,611,722,667,944,667,667,611,333,278,333,584,556,333,556,611,556,611,556,333,611,611,278,278,556,278,889,611,611,611,611,389,556,333,611,556,778,556,556,500,389,280,389,584}
};

static const char *pdf_std_fonts[]={"Times-Roman","Times-Bold","Times-Italic","Times-BoldItalic","Helvetica","Helvetica-Bold",
  "Helvetica-Oblique","Helvetica-BoldOblique","Courier","Courier-Bold","Courier-Oblique","Courier-BoldOblique","Symbol","ZapfDingbats",NULL};

void ps_write_pars(FILE *fp);
void get_ps_color(int color,float *r,float *g,float *b);
extern char this_file[];

static void pdf_add(const char *fmt,...)
{
  va_list ap;
  int n;
  size_t need;
  char tmp[2048];
  va_start(ap,fmt);
  n=vsnprintf(tmp,sizeof(tmp),fmt,ap);
  va_end(ap);
  if(n<0)return;
  if(n>=(int)sizeof(tmp))n=(int)sizeof(tmp)-1;
  need=pdf_len+(size_t)n+1;
  if(need>pdf_cap){
    size_t nc=pdf_cap?pdf_cap:65536;
    char *nb;
    while(nc<need)nc*=2;
    nb=(char *)realloc(pdf_buf,nc);
    if(nb==NULL)return;
    pdf_buf=nb;
    pdf_cap=nc;
  }
  memcpy(pdf_buf+pdf_len,tmp,(size_t)n);
  pdf_len+=(size_t)n;
  pdf_buf[pdf_len]=0;
}

static void pdf_end_text(void)
{
  if(pdf_intext){pdf_add("ET\n");pdf_intext=0;}
}

static void pdf_flush(void)
{
  pdf_end_text();
  if(pdf_inpath){pdf_add("S\n");pdf_inpath=0;}
}

static void pdf_setrgb(double r,double g,double b)
{
  pdf_flush();
  pdf_add("%.3f %.3f %.3f RG %.3f %.3f %.3f rg\n",r,g,b,r,g,b);
}

/* the font that PS_FONT names, if it is one of the 14 standard fonts of PDF; Times-Roman otherwise */
static void pdf_choose_font(void)
{
  int i;
  pdf_widx=0;
  strcpy(pdf_basefont,"Times-Roman");
  for(i=0;pdf_std_fonts[i]!=NULL;i++)
    if(strcmp(PS_FONT,pdf_std_fonts[i])==0){
      strcpy(pdf_basefont,pdf_std_fonts[i]);
      if(i<8)pdf_widx=i;
      else if(i<12)pdf_widx=-1;
      else pdf_widx=0;
      return;
    }
  plintf("PDF: %s is not one of the standard PDF fonts (Times-Roman, Helvetica, Courier, ...); Times-Roman is used.\n",PS_FONT);
}

/* the width of a string in the units of the page, for the font PS_FONT at the given size */
static double pdf_text_width(char *s,int size)
{
  double w=0.0;
  for(;*s;s++){
    int c=(unsigned char)*s;
    if(pdf_widx<0)w+=600.0;
    else if(c>=32&&c<=126)w+=pdf_widths[pdf_widx][c-32];
    else w+=500.0;
  }
  return w*size/1000.0;
}

static void pdf_string(const char *s)
{
  char tmp[600];
  int j=0;
  tmp[j++]='(';
  for(;*s&&j<590;s++){
    if(*s=='('||*s==')'||*s=='\\')tmp[j++]='\\';
    tmp[j++]=*s;
  }
  tmp[j++]=')';
  tmp[j]=0;
  pdf_add("%s",tmp);
}

static void pdf_begin(int color)
{
  free(pdf_buf);
  pdf_buf=NULL;
  pdf_len=pdf_cap=0;
  pdf_intext=pdf_inpath=0;
  pdf_rise=pdf_vs=0;
  pdf_lw=PS_LW;
  pdf_choose_font();
  PSColorFlag=(color==0)?0:1;
  /* Unlike the Postscript file, the PDF page is upright: a landscape plot (7200 by 5040 units of a tenth of a point) is on a landscape
     page, a portrait plot on a portrait page.  The page is the plot with a margin on all sides, of a tenth of a character (the
     x label hangs below the plot, and some text sticks out at the top and right). */
  {
    int m=(int)(0.1*PS_VCHAR);
    if(PS_Port){
      pdf_pagew=(int)(PS_YMAX/PS_SC+.5)+2*m;
      pdf_pageh=(int)(PS_XMAX/PS_SC+.5)+2*m;
    }
    else {
      pdf_pagew=(int)(PS_XMAX/PS_SC+.5)+2*m;
      pdf_pageh=(int)(PS_YMAX/PS_SC+.5)+2*m;
    }
    pdf_add("q\n1 0 0 1 %d %d cm\n0.1 0 0 0.1 0 0 cm\n",m,m);
  }
  pdf_add("%g w [] 0 d 0 0 0 RG 0 0 0 rg\n",PS_LW);
}

static void pdf_line(int xp1,int yp1,int xp2,int yp2)
{
  pdf_end_text();
  LastPtLine=1;
  if(NoBreakLine==1||!pdf_inpath||(!(xp1==LastPSX&&yp1==LastPSY)&&!(xp2==LastPSX&&yp2==LastPSY))){
    pdf_add("%d %d m\n%d %d l\n",xp1,yp1,xp2,yp2);
    pdf_inpath=1;
    LastPSX=xp2;
    LastPSY=yp2;
  }
  else if(xp1==LastPSX&&yp1==LastPSY){
    pdf_add("%d %d l\n",xp2,yp2);
    LastPSX=xp2;
    LastPSY=yp2;
  }
  else {
    pdf_add("%d %d l\n",xp1,yp1);
    LastPSX=xp1;
    LastPSY=yp1;
  }
  PSLines++;
  if(PSLines>=MAXPSLINE){      /* paint what there is and start again; the next segment begins with a move */
    pdf_add("S\n");
    pdf_inpath=0;
    PSLines=0;
    LastPSX=LastPSY=-100000000;
  }
}

/* the line types of the Postscript prolog: the width (a multiple of the line width, or a fixed width), the dashes in units of 10, and the color */
static void pdf_linetype(int linetype)
{
  const char *line="ba0123456789c";
  char c=line[(linetype%11)+2];
  double lw=PS_LW,r=0,g=0,b=0;
  int nd=0,d[6]={0,0,0,0,0,0},i;
  pdf_flush();
  switch(c){
  case 'b': lw=2.0*PS_LW; break;
  case 'a': lw=0.5*PS_LW; nd=2;d[0]=10;d[1]=20; break;
  case '0': break;
  case '1': nd=2;d[0]=40;d[1]=20;r=1;g=0;b=0; break;
  case '2': nd=2;d[0]=20;d[1]=30;r=.95;g=.4;b=0; break;
  case '3': nd=2;d[0]=10;d[1]=15;r=1;g=.65;b=0; break;
  case '4': nd=4;d[0]=50;d[1]=20;d[2]=10;d[3]=20;r=1;g=.8;b=0; break;
  case '5': nd=4;d[0]=40;d[1]=30;d[2]=10;d[3]=30;r=.85;g=.85;b=0; break;
  case '6': nd=4;d[0]=20;d[1]=20;d[2]=20;d[3]=40;r=.6;g=.8;b=.2; break;
  case '7': nd=6;d[0]=20;d[1]=20;d[2]=20;d[3]=20;d[4]=20;d[5]=40;r=0;g=.9;b=0; break;
  case '8': lw=16;r=0;g=.85;b=.85; break;
  case '9': lw=16;nd=2;d[0]=40;d[1]=20;r=0;g=0;b=1; break;
  case 'c': lw=16;nd=2;d[0]=20;d[1]=30;r=.62;g=.125;b=.93; break;
  }
  pdf_lw=lw;
  pdf_add("%g w ",lw);
  if(c=='a'||(PSColorFlag==0&&nd>0)){     /* the axes are always dotted; in black and white the lines are dashed */
    pdf_add("[");
    for(i=0;i<nd;i++)pdf_add("%d ",d[i]);
    pdf_add("] 0 d\n");
  }
  else pdf_add("[] 0 d\n");
  if(c=='a')pdf_add("0 0 0 RG 0 0 0 rg\n");
  else if(PSColorFlag)pdf_add("%.3f %.3f %.3f RG %.3f %.3f %.3f rg\n",r,g,b,r,g,b);
  PSLines=0;
  LastPSX=-100000000;
  LastPSY=-100000000;
}

static void pdf_circle(double x,double y,double r,int fill)
{
  double k=0.5522847498*r;
  pdf_add("%.2f %.2f m\n",x+r,y);
  pdf_add("%.2f %.2f %.2f %.2f %.2f %.2f c\n",x+r,y+k,x+k,y+r,x,y+r);
  pdf_add("%.2f %.2f %.2f %.2f %.2f %.2f c\n",x-k,y+r,x-r,y+k,x-r,y);
  pdf_add("%.2f %.2f %.2f %.2f %.2f %.2f c\n",x-r,y-k,x-k,y-r,x,y-r);
  pdf_add("%.2f %.2f %.2f %.2f %.2f %.2f c\n",x+k,y-r,x+r,y-k,x+r,y);
  pdf_add(fill?"h f\n":"h S\n");
}

/* the point markers of the prolog: P . D diamond A plus B box C cross T triangle S star K circle F filled circle */
static void pdf_point(int x,int y)
{
  int number=PointType;
  const char *point="PDABCTSKF";
  double h=PS_HTIC/2.0,v=PS_VTIC/2.0,lw=pdf_lw;
  char c;
  number%=POINT_TYPES;
  if(number<-1)number=-1;
  if(PointRadius>0)number=7;
  c=point[number+1];
  pdf_flush();
  pdf_add("[] 0 d\n");
  if(c=='D'){
    pdf_add("%.2f %.2f m %.2f %.2f l %.2f %.2f l %.2f %.2f l h S\n",(double)x,y+v,x-h,(double)y,(double)x,y-v,x+h,(double)y);
  }
  else if(c=='A'||c=='S'){
    pdf_add("%.2f %.2f m %.2f %.2f l S\n",(double)x,y-v,(double)x,y+v);
    pdf_add("%.2f %.2f m %.2f %.2f l S\n",x-h,(double)y,x+h,(double)y);
  }
  else if(c=='B'){
    pdf_add("%.2f %.2f %.2f %.2f re S\n",x-h,y-v,2*h,2*v);
  }
  if(c=='C'||c=='S'){
    pdf_add("%.2f %.2f m %.2f %.2f l S\n",x-h,y+v,x+h,y-v);
    pdf_add("%.2f %.2f m %.2f %.2f l S\n",x-h,y-v,x+h,y+v);
  }
  else if(c=='T'){
    pdf_add("%.2f %.2f m %.2f %.2f l %.2f %.2f l h S\n",(double)x,y+1.12*v,x-h,y+1.12*v-1.62*v,x+h,y+1.12*v-1.62*v);
  }
  else if(c=='K')pdf_circle(x,y,v,0);
  else if(c=='F')pdf_circle(x,y,v,1);
  if(c=='P'||c=='D'||c=='B'||c=='T')
    pdf_add("%.2f %.2f m %.2f %.2f l S\n",(double)x,y-lw/2.0,(double)x,y+lw/2.0);
  PSLines=0;
  LastPtLine=0;
}

static void pdf_frect(int x,int y,int w,int h)
{
  pdf_flush();
  pdf_add("%d %d m %d %d l %d %d l %d %d l h f\n",x,y,x,y-h,x+w,y-h,x+w,y);
}

/* text: a text object stays open while the pieces of a line are put down; ps_rel moves are vertical, and are made with the text rise */
static void pdf_abs(int x,int y)
{
  pdf_flush();
  pdf_add("BT\n1 0 0 1 %d %d Tm\n",x,y);
  pdf_intext=1;
  pdf_rise=0;
  pdf_vs=0;
}

static void pdf_rel(int x,int y)
{
  if(!pdf_intext)return;
  pdf_rise+=y;
  pdf_add("%d Ts\n",pdf_rise+pdf_vs);
}

static void pdf_fnt(int cf,int scale)
{
  if(!pdf_intext)return;
  pdf_add("/F%d %d Tf\n",cf?2:1,scale);
}

static void pdf_show(char *str,int type)
{
  if(!pdf_intext)return;
  if(type==1)pdf_vs=(int)(PS_VCHAR)/(-3);      /* Lshow lowers the line by a third of a character, and what follows too */
  pdf_add("%d Ts\n",pdf_rise+pdf_vs);
  pdf_string(str);
  pdf_add(" Tj\n");
  PSLines=0;
}

static void pdf_black(void)
{
  pdf_setrgb(0,0,0);
}

/* ps_text: PS_FONT at the standard size, justified by TextJustify and turned by TextAngle quarter turns */
static void pdf_ps_text(int x,int y,char *str)
{
  int size=PS_FONTSIZE*PS_SC,vshift=(int)(PS_VCHAR)/(-3);
  double w=pdf_text_width(str,size),xo=0.0;
  int a=TextAngle;
  pdf_black();
  if(TextJustify==CENTER)xo=-w/2.0;
  else if(TextJustify==RIGHT)xo=-w;
  if(a!=0){
    static const int cs[4]={1,0,-1,0},sn[4]={0,1,0,-1};
    int k=((a%4)+4)%4;
    pdf_add("q %d %d %d %d %d %d cm\n",cs[k],sn[k],-sn[k],cs[k],x,y);
    pdf_add("BT\n/F1 %d Tf 1 0 0 1 %.2f %d Tm\n",size,xo,vshift);
  }
  else pdf_add("BT\n/F1 %d Tf 1 0 0 1 %.2f %d Tm\n",size,x+xo,y+vshift);
  pdf_string(str);
  pdf_add(" Tj\nET\n");
  if(a!=0)pdf_add("Q\n");
  PSLines=0;
}

static void pdf_fancy_text(int x,int y,char *str,int size,int font)
{
  static int sz[]={8,10,14,18,24};
  int vshift=(int)(PS_VCHAR)/(-3);
  pdf_black();
  pdf_add("BT\n/F%d %d Tf 1 0 0 1 %d %d Tm\n",(font==1)?2:1,sz[size]*PS_SC,x,y+vshift);
  pdf_string(str);
  pdf_add(" Tj\nET\n");
  PSLines=0;
}

/* Write the page.  The file is made of seven objects: the catalog, the page tree, the page, its content, the two fonts and the information. */
static void pdf_finish(void)
{
  long off[9];
  char line[600];
  char *pars=NULL;           /* the name of the ODE file and the parameters, as the comment lines of a Postscript file */
  size_t npars=0,cpars=0;
  FILE *tmp;
  int llx=0,lly=0;
  int urx=pdf_pagew;
  int ury=pdf_pageh;
  int i;
  pdf_flush();
  pdf_add("Q\n");
  /* The comment lines of a Postscript file, which give the name of the ODE file and the parameters, so that "tail file.ps" shows them.  They are
     kept here and written at the very end of the PDF file, between the trailer and the final startxref, where a comment is allowed and
     where tail finds them: the last lines of the file are those, then startxref, its offset and %%EOF.  (They used to be in the page, which is
     in the middle of the file.)  Every line of ps_write_pars starts with a % sign, apart from the blank ones. */
  tmp=tmpfile();
  if(tmp!=NULL){
    ps_write_pars(tmp);
    rewind(tmp);
    while(fgets(line,sizeof(line),tmp)!=NULL){
      char *p=line;
      size_t n=strlen(line);
      while(*p==' ')p++;
      if(!(*p=='%'||*p=='\n'))continue;
      if(npars+n+1>cpars){
        char *nb;
        cpars=(cpars?2*cpars:4096)+n;
        nb=(char *)realloc(pars,cpars);
        if(nb==NULL){free(pars);pars=NULL;npars=cpars=0;break;}
        pars=nb;
      }
      memcpy(pars+npars,line,n);
      npars+=n;
      pars[npars]=0;
    }
    fclose(tmp);
  }
  fprintf(psfile,"%%PDF-1.4\n%%\xe2\xe3\xcf\xd3\n");
  off[1]=ftell(psfile);
  fprintf(psfile,"1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n");
  off[2]=ftell(psfile);
  fprintf(psfile,"2 0 obj\n<< /Type /Pages /Kids [3 0 R] /Count 1 >>\nendobj\n");
  off[3]=ftell(psfile);
  fprintf(psfile,"3 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [%d %d %d %d] /CropBox [%d %d %d %d] /Contents 4 0 R\n",llx,lly,urx,ury,llx,lly,urx,ury);
  fprintf(psfile,"   /Resources << /ProcSet [/PDF /Text] /Font << /F1 5 0 R /F2 6 0 R >> >> >>\nendobj\n");
  off[4]=ftell(psfile);
  fprintf(psfile,"4 0 obj\n<< /Length %lu >>\nstream\n",(unsigned long)pdf_len);
  if(pdf_len>0)fwrite(pdf_buf,1,pdf_len,psfile);
  fprintf(psfile,"endstream\nendobj\n");
  off[5]=ftell(psfile);
  fprintf(psfile,"5 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /%s /Encoding /WinAnsiEncoding >>\nendobj\n",pdf_basefont);
  off[6]=ftell(psfile);
  fprintf(psfile,"6 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /Symbol >>\nendobj\n");
  off[7]=ftell(psfile);
  fprintf(psfile,"7 0 obj\n<< /Producer (xppaut) /Creator (xppaut) /Title ");
  {
    char t[300];
    int j=0;
    const char *s=this_file;
    t[j++]='(';
    for(;*s&&j<280;s++){
      if(*s=='('||*s==')'||*s=='\\')t[j++]='\\';
      if((unsigned char)*s>=32&&(unsigned char)*s<127)t[j++]=*s;
    }
    t[j++]=')';t[j]=0;
    fprintf(psfile,"%s",t);
  }
  if(pars!=NULL){       /* the same text on one line, as the subject of the document: it survives programs that rewrite the file */
    size_t k;
    int j=0,last=' ';
    char *sj=(char *)malloc(npars+4);
    if(sj!=NULL){
      for(k=0;k<npars&&j<1500;k++){
        int c=(unsigned char)pars[k];
        if(c=='%')continue;
        if(c=='\n')c=' ';
        if(c<32||c>126)continue;
        if(c==' '&&last==' ')continue;
        if(c=='('||c==')'||c=='\\')sj[j++]='\\';
        sj[j++]=(char)c;
        last=c;
      }
      sj[j]=0;
      fprintf(psfile," /Subject (%s)",sj);
      free(sj);
    }
  }
  fprintf(psfile," >>\nendobj\n");
  off[8]=ftell(psfile);
  fprintf(psfile,"xref\n0 8\n0000000000 65535 f \n");
  for(i=1;i<=7;i++)fprintf(psfile,"%010ld 00000 n \n",off[i]);
  fprintf(psfile,"trailer\n<< /Size 8 /Root 1 0 R /Info 7 0 R >>\n");
  if(pars!=NULL){
    fputs(pars,psfile);
    if(npars>0&&pars[npars-1]!='\n')fputc('\n',psfile);
  }
  fprintf(psfile,"startxref\n%ld\n%%%%EOF\n",off[8]);
  free(pars);
  free(pdf_buf);
  pdf_buf=NULL;
  pdf_len=pdf_cap=0;
}

int ps_init(filename,color)
char *filename;
int color;
{
  int i;
 {   /* a name that ends in .pdf is written as a PDF file */
   int nn=(int)strlen(filename);
   PS_PDF=(nn>4&&strcasecmp(filename+nn-4,".pdf")==0);
 }
 if((psfile=fopen(filename,PS_PDF?"wb":"w"))==NULL){
    PS_PDF=0;
    err_msg("Cannot open file ");
    return(0);
  }
  init_ps();
 PltFmtFlag=1;
 PSLines=0;
 LastPSX=-10000;
 LastPSY=-10000;
 if(PS_PDF){pdf_begin(color);return(1);}
 fprintf(psfile,"%%!PS-Adobe-2.0\n");
 fprintf(psfile,"%%Creator: xppaut\n");
 fprintf(psfile,"%%%%BoundingBox: %d %d %d %d\n",PS_XOFF,PS_YOFF,
	 (int)(PS_YMAX/PS_SC+.5+PS_YOFF+0.1*PS_VCHAR),(int)(PS_XMAX/PS_SC+.5+PS_XOFF+0.1*PS_VCHAR));
 fprintf(psfile,"/xppdict 40 dict def\nxppdict begin\n");
 if(color==0){
   fprintf(psfile, "/Color false def \n");
   PSColorFlag=0;
 }
 else {
   fprintf(psfile, "/Color true def \n");
   fprintf(psfile,"/RGB {setrgbcolor currentpoint stroke moveto} def\n");
   fprintf(psfile,"/RGb {setrgbcolor } def\n");
   PSColorFlag=1;
 }
 fprintf(psfile,"/xpplinewidth %.3f def\n",PS_LW);
 fprintf(psfile,"/vshift %d def\n", (int)(PS_VCHAR)/(-3));
 fprintf(psfile,"/dl {%d mul} def\n",PS_SC); /* dash length */
 fprintf(psfile,"/hpt %.1f def\n",PS_HTIC/2.0);
 fprintf(psfile,"/vpt %.1f def\n",PS_VTIC/2.0);
 for ( i=0; PS_header[i] != NULL; i++)
   fprintf(psfile,"%s",PS_header[i]);
 fprintf(psfile,"end\n");
 fprintf(psfile,"%%%%EndProlog\n");
 fprintf(psfile,"xppdict begin\n");
 fprintf(psfile,"gsave\n");
 fprintf(psfile,"%d %d translate\n",PS_XOFF,PS_YOFF);
 fprintf(psfile,"%.3f %.3f scale\n", 1./PS_SC,1./PS_SC);
 if(!PS_Port)
   fprintf(psfile,"90 rotate\n0 %d translate\n", -PS_YMAX);
 /* fprintf(psfile,"% 0 setgray\n"); */
 fprintf(psfile,"/%s findfont %d ",PS_FONT,PS_FONTSIZE*PS_SC);
 fprintf(psfile,"scalefont setfont\n");
 fprintf(psfile,"newpath\n");
 return(1);
}

void ps_stroke()
{
  if(PS_PDF){pdf_flush();return;}
  fprintf(psfile,"stroke\n");
}

void ps_do_color(int color)
{
 float r,g,b;
 /* this doesn work very well */
 if(PltFmtFlag==0)return;
 /* if(color==0) */
   /* fprintf(psfile,"0 setgray\n"); */
 /* plintf("color=%d\n",color); */
 if(PSColorFlag==0)return;
 get_ps_color(color,&r,&g,&b);
 /*  if(LastPtLine)
   fprintf(psfile,"%f %f %f RGB\n",r,g,b);
   else */ 
   if(PS_PDF){pdf_setrgb(r,g,b);return;}
   fprintf(psfile,"%f %f %f RGb\n",r,g,b);  
 		
 
}

void ps_setcolor(color)
     int color;
{
  int i;
 static float pscolor[]={    0.0, 0.0, 0.0, /* BLACK */
                    1.,   0.,  0.,  /*RED*/
		   .94, .39,  0.0, /*REDORANGE*/
		   1.0, .647, 0.0, /*ORANGE*/
                   1.0, .803, 0.0, /*YELLOWORANGE*/
                   1.0, 1.0 , 0.0, /*YELLOW*/
		   .60, .80,  .196, /*YELLOWGREEN*/
                   0.0, 1.0, 0.0,   /*GREEN*/
		   0.0, 1.0, 1.0,  /*BLUEGREEN*/
		   0.0, 0.0, 1.0, /*BLUE */
                   .627, .125, .94 /*VIOLET*/
		   };
  char bob[100];
  if(color==0)i=0;
  else i=3*(color-19);
 
   if(PS_PDF){pdf_setrgb(pscolor[i],pscolor[i+1],pscolor[i+2]);return;}
   sprintf(bob," %.3f %.3f %.3f setrgbcolor", pscolor[i],pscolor[i+1],pscolor[i+2]);
  ps_write(bob);
}

void ps_end()
{
 if(PS_PDF){
   pdf_finish();
   fclose(psfile);
   PS_PDF=0;
   PltFmtFlag=0;
   if(Xup)init_x11();
   return;
 }
 ps_write("stroke");
 ps_write("grestore");
 ps_write("end");
 ps_write("showpage");
 ps_write_pars(psfile);
 fclose(psfile);
 PltFmtFlag=0;
 if(Xup)init_x11(); 
}

void ps_bead(x,y)
int x,y;
{
	/*fprintf(psfile,"%d %d F\n",x,y);*/
}

void ps_frect(x,y,w,h)
     int x,y,w,h;
{
 if(PS_PDF){pdf_frect(x,y,w,h);return;}
	
	fprintf(psfile," newpath %d %d M %d %d R %d %d R %d %d R closepath fill\n",x,y,0,-h,w,0,0,h);	
}

void ps_last_pt_off()
{
  LastPtLine=0;
}

void ps_line(xp1,yp1,xp2,yp2)
int xp1,yp1,xp2,yp2;
{
 if(PS_PDF){pdf_line(xp1,yp1,xp2,yp2);return;}
 LastPtLine=1;
 if(NoBreakLine==1){
   fprintf(psfile,"%d %d M\n%d %d L\n",xp1,yp1,xp2,yp2);
 LastPSX=xp2;
 LastPSY=yp2;
 chk_ps_lines();
   return;
 }
 if(xp1==LastPSX&&yp1==LastPSY){
   LastPSX=xp2;
   LastPSY=yp2;
   fprintf(psfile,"%d %d L\n",xp2,yp2);
   chk_ps_lines();
   return;
 }
 if(xp2==LastPSX&&yp2==LastPSY){
     LastPSX=xp1;
     LastPSY=yp1;
     fprintf(psfile,"%d %d L\n",xp1,yp1);
     chk_ps_lines();
     return;
   }
  fprintf(psfile,"%d %d M\n%d %d L\n",xp1,yp1,xp2,yp2);
 LastPSX=xp2;
 LastPSY=yp2;
 chk_ps_lines();
 }
 
void chk_ps_lines()
{
  PSLines++;
  if(PSLines>=MAXPSLINE){
    fprintf(psfile,"currentpoint stroke moveto\n");
    PSLines=0;
  }
}
   
void ps_linetype(linetype)
int linetype;
{
 if(PS_PDF){pdf_linetype(linetype);return;}
char *line = "ba0123456789c"; 

	fprintf(psfile,"LT%c\n", line[(linetype%11)+2]);
	PSLines=0;
        LastPSX=-100000000;
        LastPSY=-100000000;
}

 
 
void ps_point(x,y)
     int x,y;
 
{
  int number=PointType;
  char *point="PDABCTSKF";
  if(PS_PDF){pdf_point(x,y);return;}
  number %= POINT_TYPES;
  if(number < -1) 
    number = -1;
  if(PointRadius>0)number=7;
  fprintf(psfile,"%d %d %c\n",x,y,point[number+1]);
  PSLines=0;
 LastPtLine=0;
}


void ps_write(str)
char *str;
{
  if(PS_PDF)return;
  fprintf(psfile,"%s\n",str);
}

void ps_fnt(int cf,int scale)
{
  if(PS_PDF){pdf_fnt(cf,scale);return;}
  if(cf==0) 
    fprintf(psfile,"/%s findfont %d scalefont setfont \n",PS_FONT,scale);
  else
    fprintf(psfile,"%d Symfnt\n",scale);
}


void ps_show(char *str,int type)
{
  char ch;
  if(PS_PDF){pdf_show(str,type);return;}
  putc('(',psfile);
  ch = *str++;
  while(ch!='\0') {
    if ( (ch=='(') || (ch==')') || (ch=='\\') )
      putc('\\',psfile);
    putc(ch,psfile);
    ch = *str++;
  }
  if(type==1)
    fprintf(psfile,") Lshow\n");
  else
    fprintf(psfile,") show\n");
 PSLines=0;
}

void ps_abs(x,y)
     int x,y;
{
  if(PS_PDF){pdf_abs(x,y);return;}
  fprintf(psfile,"%d %d moveto \n",x,y);
}

void ps_rel(x,y)
     int x,y;
{
  if(PS_PDF){pdf_rel(x,y);return;}
  fprintf(psfile,"%d %d rmoveto \n",x,y);
}

void special_put_text_ps(x,y,str,size)
     int x,y,size;
     char *str;
{
  int i=0,j=0,type=1;
  int cf=0;
  /*int cs;*/
  int n=strlen(str);
  int cy=0;
  char tmp[256],c;
  int sub,sup,pssz;
  static int sz[]={8,10,14,18,24};    
  /*cs=size; Not used anywhere*/
  /* plintf(" %s size %d \n",str,size); */
  if(PS_PDF)pdf_black();
  else fprintf(psfile, "0 0 0 setrgbcolor \n");
  ps_abs(x,y);
  pssz=sz[size]*PS_SC;
  sub=.3*pssz;
  sup=.6*pssz;
  /* set the size here! */
  ps_fnt(cf,pssz);
  while(i<n){
    c=str[i];
    if(c=='\\'){      
      i++;
      c=str[i];
      tmp[j]=0; /* end the current buffer */
      if(strlen(tmp)>0){
	ps_show(tmp,type);
	type=0;
      }

      
      j=0;
      if(c=='0'){
        cf=0;
	ps_fnt(cf,pssz);

      }
      if(c=='n'){

	ps_rel(0,-cy);
	cy=0;
	pssz=PS_SC*sz[size];
	ps_fnt(cf,pssz);
      }
      if(c=='s'){

	cy=cy-sub;
	ps_rel(0,-sub);
	pssz=3*PS_SC*sz[size]/5;
	ps_fnt(cf,pssz);
      }
      if(c=='S'){
	pssz=3*PS_SC*sz[size]/5;
	cy=cy+sup;
        ps_rel(0,sup);
	ps_fnt(cf,pssz);
      }
      if(c=='1'){

	cf=1;
	ps_fnt(cf,pssz);
      }
    
      i++;
    }
    else {
      tmp[j]=c;
      j++;
      i++;
    }
  }
  tmp[j]=0;
  if(strlen(tmp)>0)
    ps_show(tmp,type);
      

}
    
      
      
void fancy_ps_text(x,y,str,size,font)
     int x,y,font,size;
     char *str;
{

  static int sz[]={8,10,14,18,24};
  char ch;
  if(PS_PDF){pdf_fancy_text(x,y,str,size,font);return;}
    fprintf(psfile, "0 0 0 setrgbcolor \n");
  switch(font){
 
   case 1:
     fprintf(psfile,"/Symbol findfont %d ",sz[size]*PS_SC);
     fprintf(psfile,"scalefont setfont\n");
     break;
    default:
     fprintf(psfile,"/%s findfont %d ",PS_FONT,sz[size]*PS_SC);
     fprintf(psfile,"scalefont setfont\n");
     break;
   }
  fprintf(psfile,"%d %d moveto\n",x,y);
  putc('(',psfile);
  ch = *str++;
  while(ch!='\0') {
    if ( (ch=='(') || (ch==')') || (ch=='\\') )
      putc('\\',psfile);
    putc(ch,psfile);
    ch = *str++;
  }
  fprintf(psfile,") Lshow\n");
 PSLines=0;
}

void ps_text(x,y,str)
int x,y;
char *str;
{
 char ch;
 if(PS_PDF){pdf_ps_text(x,y,str);return;}
  fprintf(psfile, "0 0 0 setrgbcolor \n");
  fprintf(psfile,"/%s findfont %d ",PS_FONT,PS_FONTSIZE*PS_SC);
 fprintf(psfile,"scalefont setfont\n");
 fprintf(psfile,"%d %d moveto\n",x,y);
 if (TextAngle != 0)
   fprintf(psfile,"currentpoint gsave translate %d rotate 0 0 moveto\n"
	   ,TextAngle*90);
 putc('(',psfile);
 ch = *str++;
 while(ch!='\0') {
   if ( (ch=='(') || (ch==')') || (ch=='\\') )
     putc('\\',psfile);
   putc(ch,psfile);
   ch = *str++;
 }
 switch(TextJustify) {
 case LEFT : fprintf(psfile,") Lshow\n");
   break;
 case CENTER : fprintf(psfile,") Cshow\n");
   break;
 case RIGHT : fprintf(psfile,") Rshow\n");
   break;
 }
 if (TextAngle != 0)
   fprintf(psfile,"grestore\n");
 PSLines=0;
}



 
 













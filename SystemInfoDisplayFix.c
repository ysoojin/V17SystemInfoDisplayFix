/* MIT; based on SystemInfoDisplayFix by sahinkaa. iOS 17 diagnostic build. */
typedef void *id;
typedef void *Class;
typedef void *SEL;
typedef void *Method;
typedef void (*IMP)(void);
typedef unsigned long U;
extern Class objc_getClass(const char *);
extern SEL sel_registerName(const char *);
extern Method class_getInstanceMethod(Class,SEL);
extern IMP method_getImplementation(Method);
extern const char *method_getTypeEncoding(Method);
extern _Bool class_addMethod(Class,SEL,IMP,const char *);
extern IMP method_setImplementation(Method,IMP);
extern void objc_msgSend(void);
extern void syslog(int,const char *,...);
extern int strcmp(const char *,const char *);
extern char *strstr(const char *,const char *);
extern unsigned int _dyld_image_count(void);
extern const char *_dyld_get_image_name(unsigned int);
extern void dispatch_async_f(void *,void *,void (*)(void *));
extern void dispatch_after_f(unsigned long long,void *,void *,void (*)(void *));
extern unsigned long long dispatch_time(unsigned long long,long long);
extern char _dispatch_main_q;
#define LOG(...) syslog(5,"[SystemInfoDisplayFix 1.2] " __VA_ARGS__)
#define SEND(T) ((T)objc_msgSend)
static id (*orig)(id,SEL);
static unsigned tries;
static int hooked, reported;
static SEL S(const char *s){return sel_registerName(s);}
static int responds(id o,SEL s){return o && SEND(_Bool(*)(id,SEL,SEL))(o,S("respondsToSelector:"),s);}
static int legacy(id o){
 if(!responds(o,S("identifier")))return 0;
 id i=SEND(id(*)(id,SEL))(o,S("identifier"));
 if(!responds(i,S("UTF8String")))return 0;
 const char *s=SEND(const char *(*)(id,SEL))(i,S("UTF8String"));
 return s && (!strcmp(s,"res_pss")||!strcmp(s,"backlight_power"));
}
static id fixed(id self,SEL cmd){
 id a=orig(self,cmd); unsigned removed=0;
 if(!responds(a,S("count"))||!responds(a,S("objectAtIndex:")))return a;
 U n=SEND(U(*)(id,SEL))(a,S("count"));
 while(n){--n; id row=SEND(id(*)(id,SEL,U))(a,S("objectAtIndex:"),n);
  if(!legacy(row))continue;
  if(!responds(a,S("removeObjectAtIndex:"))){if(!reported++)LOG("immutable specifiers; not modifying cache");break;}
  SEND(void(*)(id,SEL,U))(a,S("removeObjectAtIndex:"),n);++removed;
 }
 if(removed)LOG("removed %u rows",removed);return a;
}
static void noop(id self,SEL cmd){(void)self;(void)cmd;}
static void replace(Class c,SEL s,Method m,IMP p){if(!class_addMethod(c,s,p,method_getTypeEncoding(m)))method_setImplementation(class_getInstanceMethod(c,s),p);}
static int loaded(void){for(unsigned i=0;i<_dyld_image_count();++i){const char *p=_dyld_get_image_name(i);if(p && strstr(p,"/SystemInfo.dylib"))return 1;}return 0;}
static void poll(void *unused){
 (void)unused;if(hooked)return;++tries;
 Class c=objc_getClass("DBSSettingsController");SEL s=S("specifiers"),u=S("updateBacklightPower");
 Method m=c?class_getInstanceMethod(c,s):0,h=c?class_getInstanceMethod(c,u):0;
 int image=loaded();
 if(tries==1||tries%40==0)LOG("attempt %u: image=%d class=%d method=%d helper=%d",tries,image,!!c,!!m,!!h);
 if(m&&h){IMP p=method_getImplementation(m);if(p&&p!=(IMP)fixed){orig=(id(*)(id,SEL))p;replace(c,s,m,(IMP)fixed);replace(c,u,h,(IMP)noop);hooked=1;LOG("hook installed");return;}}
 if(tries<240)dispatch_after_f(dispatch_time(0,250000000),&_dispatch_main_q,0,poll);else LOG("timeout; no changes made");
}
__attribute__((constructor)) static void start(void){LOG("loaded");dispatch_async_f(&_dispatch_main_q,0,poll);}

// Aspecto de Paloma: temas, cristal, iconos, burbujas, codigo de entrada
#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
UIColor *rgb(unsigned c); UIColor *rgba(unsigned c, CGFloat a); UIFont *fu(CGFloat t, BOOL n);
#define AJ [NSUserDefaults standardUserDefaults]
#define MAIN(b) dispatch_async(dispatch_get_main_queue(), b)
BOOL oscuro(void); int nAcento(void); int nFondo(void); NSString *rutaFondo(void); unsigned acento(int i, int cual); NSString *nomFondo(int i);
#define TINTA (oscuro() ? rgb(0xF2F4F8) : rgb(0x1B2230))
#define SUAVE (oscuro() ? rgba(0xE6EAF5, .62) : rgba(0x26304A, .62))
#define LINEA (oscuro() ? rgba(0xffffff, .09) : rgba(0x1B2230, .08))
#define ACENTO rgb(acento(nAcento(), oscuro() ? 0 : 1))
UIImage *fondo(int i, BOOL osc, CGFloat lado); UIImage *icono(NSString *n, CGFloat l, UIColor *c); unsigned tinte(NSString *s); NSString *cuando(long long h, BOOL corto); NSString *hora(long long h, NSString *f); int dia(long long h); NSString *dura(int s);
UILabel *letra(CGFloat t, BOOL n, UIColor *c, UIView *v); void bota(UIView *v, CGFloat de); BOOL soloEmoji(NSString *t); NSAttributedString *adorna(NSString *t, UIFont *f, UIColor *c);  // *negrita* _cursiva_ ~tachado~ `fija` y enlaces; nil si no hay nada de eso
@interface Vidrio : UIView { @public CGFloat radio, tupido; } + (Vidrio *)en:(UIView *)v radio:(CGFloat)r tupido:(CGFloat)t; @end
@interface Boton : UIButton { @public BOOL lleno; CGFloat radio; } + (Boton *)icono:(NSString *)i lado:(CGFloat)l lleno:(BOOL)ll en:(UIView *)v a:(id)q :(SEL)s; + (Boton *)texto:(NSString *)t lleno:(BOOL)ll en:(UIView *)v a:(id)q :(SEL)s; - (void)icono:(NSString *)i lado:(CGFloat)l; @end
@interface Men : NSObject { @public NSDictionary *d; NSString *k; NSAttributedString *at; BOOL fecha, nom, sigue, yo, grande, linea, gif; CGFloat alto, W; CGRect caja, rcita, rmed, rtxt; } - (id)initCon:(NSDictionary *)d fecha:(BOOL)f nom:(BOOL)n sigue:(BOOL)s ancho:(CGFloat)w; @end
@interface Globo : UIView { @public Men *m; UIImage *img; float prog; int est; NSString *nota; } @end  // est: 0 nada, 1 bajando, 2 listo, 3 sonando, 4 fallo
@interface Burbuja : UITableViewCell { @public Globo *g; } @end
@interface Lienzo : UIView { @public NSDictionary *d; BOOL sel; UIImage *cara; NSString *hace; } @end
@interface Fila : UITableViewCell { @public Lienzo *z; } @end
@interface Cuadros : UIView { @public NSString *p; int n; } @end
@interface Candado : UIView { @public UILabel *tit; NSString *va, *primera; void (^abre)(void); } - (void)tecla:(UIButton *)b; @end

@interface Tecleo : UIView @end // burbuja con tres puntos que botan

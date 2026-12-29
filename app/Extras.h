// Lapiz para pintar sobre una foto, visor de estados y formulario de encuesta
#import "Paneles.h"
@interface Lapiz : UIView { @public UIColor *tinta; int n; } - (void)deshaz; - (UIImage *)sobre:(UIImage *)f; - (void)traza:(NSArray *)puntos; @end
@interface Historia : Capa + (Historia *)en:(UIView *)v lista:(NSArray *)l nombre:(NSString *)n cara:(UIImage *)c ruta:(NSString *(^)(NSDictionary *))r pide:(int (^)(NSDictionary *))p visto:(void (^)(NSDictionary *))w; - (void)pasa:(int)d; - (NSString *)video; @end  // pide: lo baja si hace falta y dice como va (1 bajando, 4 fallo)
@interface Sondeo : Capa <UITextFieldDelegate> { @public NSArray *campos; UISwitch *varias; } + (Sondeo *)en:(UIView *)v manda:(void (^)(NSString *p, NSArray *ops, BOOL varias))m; - (void)ya; @end
@interface Papel : Capa <UIWebViewDelegate, UIScrollViewDelegate> + (Papel *)en:(UIView *)v ruta:(NSString *)r otra:(void (^)(CGRect))o; @end  // lee PDF, Word, Excel, texto e imagenes; otra = abrir en otra app

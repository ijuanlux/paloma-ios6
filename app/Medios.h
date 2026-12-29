// Capas que salen encima: visor de fotos, previa antes de enviar, menu de un mensaje, ajustes. Y el almacen de archivos
#import "Piezas.h"
BOOL esGif(NSDictionary *d); /* GIF de WhatsApp: un video mudo con la marca gifPlayback */
@interface Gif : UIView { @public NSString *quien; } + (Gif *)con:(NSString *)ruta id:(NSString *)i llena:(BOOL)l; - (BOOL)malo; - (void)para; @end // da vueltas solo, sin sonido
NSString *carpeta(NSString *sub); NSString *archivo(NSString *id_, NSString *k); BOOL hay(NSString *ruta); UIImage *mini(NSString *ruta, int lado); UIImage *redonda(UIImage *i, CGFloat l); UIImage *encoge(UIImage *i, CGFloat lado); UIImage *cuadro(NSString *video);
@interface Capa : UIView { @public void (^fuera)(void); } - (void)entra; - (void)sale; @end
@interface Visor : Capa <UIScrollViewDelegate> + (void)abre:(NSString *)ruta pie:(NSString *)p en:(UIView *)v; @end
@interface Previa : Capa <UITextFieldDelegate> { @public UITextField *pie; UIView *lap; UIImage *orig; void (^manda)(NSString *pie); } + (Previa *)con:(UIImage *)i video:(BOOL)v titulo:(NSString *)t en:(UIView *)s; - (void)teclado:(CGFloat)t; - (void)pinta; - (UIImage *)final; @end
@interface Menu : Capa + (Menu *)en:(UIView *)v junto:(CGRect)r caras:(NSArray *)c mia:(NSString *)mia filas:(NSArray *)f elige:(void (^)(NSString *q, BOOL cara))e; @end  // filas: @[icono, texto]
@interface Ajustes : Capa + (void)en:(UIView *)v cambia:(void (^)(void))c accion:(void (^)(NSString *))a; @end

// Paneles nuevos: elegir a quien reenviar, ficha del chat (datos, gente y galeria) y stickers para mandar
#import "Medios.h"
typedef void (^Imagen)(NSDictionary *m, void (^ok)(UIImage *)); // pide una miniatura; contesta en la pantalla
@interface Elector : Capa <UITableViewDataSource, UITableViewDelegate, UITextFieldDelegate> { @public NSMutableArray *son; } + (Elector *)en:(UIView *)v busca:(void (^)(NSString *w, void (^ok)(NSArray *)))b cara:(UIImage *(^)(NSString *))c elige:(void (^)(NSArray *jids))e; - (void)marca:(NSDictionary *)d; - (void)ya; @end
@interface Ficha : Capa { @public NSString *jid; } + (Ficha *)en:(UIView *)v jid:(NSString *)j nombre:(NSString *)n cara:(UIImage *)c mudo:(BOOL)m fijo:(BOOL)f imagen:(Imagen)i accion:(void (^)(NSString *q, id x))a; - (void)desc:(NSString *)d gente:(NSArray *)g; - (void)galeria:(NSArray *)g; @end  // gente: jid nom adm
@interface Pegas : Capa + (Pegas *)en:(UIView *)v lista:(NSArray *)l imagen:(Imagen)i elige:(void (^)(NSDictionary *))e; - (void)toca:(UIButton *)b; @end

// Banco de GIF: panel que ocupa el sitio del teclado; al buscar, el teclado sube y el panel se queda encima
#import "Medios.h"
@interface Banco : UIView <UICollectionViewDataSource, UICollectionViewDelegate, UITextFieldDelegate> { @public UITextField *bus; NSString *clave; NSArray *mios; void (^web)(NSString *url, NSString *ruta, void (^ok)(BOOL k, int cod)); void (^manda)(NSString *ruta, int w, int h); void (^cierra)(void); void (^guardaClave)(NSString *); /* nil = olvidarla */ }
+ (Banco *)en:(UIView *)v; - (void)arranca; - (void)para; - (void)elige:(int)n; - (void)envia; - (void)busca:(NSString *)x; @end

// Caja: chats y mensajes guardados en el iPad (sqlite). Todo se llama desde una sola cola
#import <Foundation/Foundation.h>
@interface Caja : NSObject
- (id)initWithRuta:(NSString *)r;
- (int)aparta;                                          // quita de la vista las copias HD guardadas de antes
- (NSString *)uno:(NSString *)jid;                       // lid -> telefono si se conoce
- (NSString *)nombre:(NSString *)jid;
- (NSString *)evento:(NSDictionary *)e abierto:(NSString *)chat;   // devuelve el chat que cambia, "*" si cambia todo, nil si nada
- (NSArray *)chats:(NSString *)busca;                    // jid nom h sin x yo e
- (NSArray *)mensajes:(NSString *)chat tope:(int)n;      // id yo de nom h t x e + adjunto (k b mini w h_ s) + cita (cid cde cx cnom) + rs
- (void)apunta:(NSString *)texto chat:(NSString *)c local:(NSString *)l cita:(NSDictionary *)ci;
- (void)apunta:(NSString *)k texto:(NSString *)x chat:(NSString *)c local:(NSString *)l w:(int)w h:(int)h s:(int)s mini:(NSString *)m;
- (NSDictionary *)ancla:(NSString *)chat;                // mensaje desde el que pedir lo anterior si faltan adjuntos; nil si no falta nada
- (NSArray *)chats:(NSString *)busca filtro:(int)f;      // 0 todos, 1 sin leer, 2 grupos, 3 archivados
- (NSArray *)halla:(NSString *)w en:(NSString *)chat;    // mensajes que lo dicen (w vacio: los destacados); chat nil = en todos
- (int)desde:(NSString *)id_ en:(NSString *)chat;        // cuantos mensajes hay desde ese hasta el ultimo
- (NSArray *)galeria:(NSString *)chat; - (NSArray *)galeria:(NSString *)chat tope:(int)n; - (NSArray *)stickers; - (NSArray *)videos;
- (void)calla:(NSString *)chat :(long long)hasta; - (BOOL)mudo:(NSString *)chat;  // hasta: 0 suena, -1 siempre callado
- (NSDictionary *)borradores; - (void)borrador:(NSString *)x de:(NSString *)chat;
- (NSDictionary *)encuesta:(NSString *)id_ en:(NSString *)chat; - (void)apunta:(NSString *)pregunta opciones:(NSArray *)o varias:(BOOL)v chat:(NSString *)c local:(NSString *)l;
- (NSArray *)estados; - (NSArray *)estadosDe:(NSString *)jid; - (void)visto:(NSString *)id_;  // solo los de las ultimas 24 h
- (void)archiva:(NSString *)chat;
- (void)quita:(NSString *)id_ chat:(NSString *)c;
- (NSArray *)leido:(NSString *)chat;                     // lo que habia sin leer (id, de) y pone el contador a cero
- (int)sinLeer;
- (void)borraTodo;
- (void)cierra;
@end

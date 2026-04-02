import json, os, random, time
from config import COOKIES_DIR

def cargar_cuentas(archivo="accounts.json"):
    with open(archivo, "r", encoding="utf-8") as f:
        return json.load(f)

def esperar(minimo, maximo):
    t = random.uniform(minimo, maximo)
    print(f"   Esperando {t:.1f}s...")
    time.sleep(t)

def guardar_cookies(context, username):
    os.makedirs(COOKIES_DIR, exist_ok=True)
    ruta = f"{COOKIES_DIR}/{username}.json"
    with open(ruta, "w") as f:
        json.dump(context.cookies(), f)
    print(f"   Cookies guardadas")

def cargar_cookies(context, username):
    ruta = f"{COOKIES_DIR}/{username}.json"
    if os.path.exists(ruta):
        try:
            with open(ruta, "r") as f:
                cookies = json.load(f)
            if cookies:
                context.add_cookies(cookies)
                print(f"   Cookies cargadas")
                return True
            else:
                os.remove(ruta)
                return False
        except:
            os.remove(ruta)
            return False
    return False

import json
import os
from playwright.sync_api import sync_playwright
from utils import cargar_cuentas, esperar, guardar_cookies, cargar_cookies
from config import BONUS_URL, DELAY_CUENTA


def reclamar_bono(page, username, password):
    print(f"   Abriendo pagina de bonos...")
    page.goto(BONUS_URL)
    page.wait_for_load_state("networkidle")

    # Cerrar primer popup
    try:
        page.get_by_role("button", name="Cancelar").wait_for(timeout=5000)
        page.get_by_role("button", name="Cancelar").click()
        print(f"   Primer popup cerrado")
        esperar(1, 1)
    except:
        print(f"   Sin primer popup")

    # Cerrar segundo popup
    try:
        page.get_by_role("button", name="Cancelar").wait_for(timeout=5000)
        page.get_by_role("button", name="Cancelar").click()
        print(f"   Segundo popup cerrado")
        esperar(1, 1)
    except:
        print(f"   Sin segundo popup")

    # Verificar si el boton de bono esta disponible
    print(f"   Verificando si hay bono disponible...")
    try:
        page.wait_for_selector("text=Obtener ahora", timeout=10000)
    except:
        print(f"   No hay bono disponible para {username}, saltando...")
        return False

    print(f"   Haciendo clic en el bono...")
    page.get_by_text("Obtener ahora").click()

    print(f"   Llenando usuario...")
    page.get_by_role("combobox", name="Email / Phone / Username").wait_for(timeout=10000)
    page.get_by_role("combobox", name="Email / Phone / Username").click()
    page.get_by_role("combobox", name="Email / Phone / Username").fill(username)
    page.keyboard.press("Escape")
    esperar(1, 1)

    print(f"   Llenando contrasena...")
    campo_pass = page.locator("div:nth-child(2) > .adm-list-item-content > .adm-list-item-content-main > .adm-form-item-child > .adm-form-item-child-inner > .GbLoginInput_root__mlVsL")
    campo_pass.wait_for(timeout=10000)
    campo_pass.click()
    esperar(0.5, 1)
    page.locator("input[type='password']").fill(password)
    esperar(0.5, 1)

    print(f"   Iniciando sesion...")
    esperar(3, 3)
    try:
        page.locator("#C000043").get_by_role("button", name="Iniciar sesi").click()
        print(f"   Clic exitoso (metodo 1)")
    except:
        try:
            page.get_by_role("button", name="Iniciar sesi").last.click()
            print(f"   Clic exitoso (metodo 2)")
        except:
            page.keyboard.press("Enter")
            print(f"   Clic exitoso (metodo 3 - Enter)")

    page.wait_for_load_state("networkidle")
    esperar(2, 2)

    # Hacer clic en el boton de bono nuevamente despues de iniciar sesion
    print(f"   Aceptando bono despues de iniciar sesion...")
    try:
        page.wait_for_selector("text=Obtener ahora", timeout=10000)
        page.get_by_text("Obtener ahora").click()
        print(f"   Bono aceptado")
        esperar(3, 3)
    except:
        print(f"   Bono ya fue procesado automaticamente")

    print(f"   Esperando 7 segundos...")
    esperar(7, 7)
    print(f"   Proceso completado para {username}")
    return True


def procesar_cuenta(browser, cuenta):
    username = cuenta["username"]
    password = cuenta["password"]
    print(f"\nCuenta: {username}")

    context = browser.new_context(
        user_agent=(
            "Mozilla/5.0 (Windows NT 10.0; Win64; x64) "
            "AppleWebKit/537.36 (KHTML, like Gecko) "
            "Chrome/120.0.0.0 Safari/537.36"
        )
    )
    page = context.new_page()

    hay_cookies = cargar_cookies(context, username)
    if hay_cookies:
        print("   Sesion previa encontrada, intentando usarla...")

    try:
        reclamar_bono(page, username, password)
        guardar_cookies(context, username)
    except Exception as e:
        print(f"   Error: {e}")

    context.close()
    print(f"   Cuenta finalizada, continuando...")


def main():
    cuentas = cargar_cuentas()
    print(f"{len(cuentas)} cuenta(s) encontradas\n")

    with sync_playwright() as p:
        browser = p.chromium.launch(headless=False)

        for i, cuenta in enumerate(cuentas):
            procesar_cuenta(browser, cuenta)
            if i < len(cuentas) - 1:
                print(f"\nSiguiente cuenta en 7 segundos...")
                esperar(7, 7)

        browser.close()

    print("\nProceso terminado")


if __name__ == "__main__":
    main()
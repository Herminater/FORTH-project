from playwright.sync_api import sync_playwright
import time

# The Forth command you want to enter
forth_command = "10 10 +"

with sync_playwright() as p:
    # Launch Chromium in headless mode
    browser = p.chromium.launch(headless=True)
    page = browser.new_page()

    # Open the EasyForth page
    page.goto("https://skilldrick.github.io/easyforth/")

    # Wait for the editor to load
    page.wait_for_selector("input.editor-text")

    # Type the Forth command into the editor
    page.fill("input.editor-text", forth_command)

    # Press Enter to simulate submission
    page.keyboard.press("Enter")

    # Give EasyForth a moment to process
    time.sleep(1)

    # Grab the output from the last line
    output = page.eval_on_selector(".prev-lines p:last-child", "el => el.innerText")
    print("Output:", output)

    # Close the browser
    browser.close()

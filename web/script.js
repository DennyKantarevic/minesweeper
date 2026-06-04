const button = document.querySelector("#copy-command");
const command = document.querySelector("#launch-command");

button.addEventListener("click", async () => {
  try {
    await navigator.clipboard.writeText(command.textContent.trim());
    button.textContent = "Copied";
  } catch {
    button.textContent = "Select text";
  }

  window.setTimeout(() => {
    button.textContent = "Copy command";
  }, 1600);
});


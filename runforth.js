import Forth from "./forth2/easyforth/javascripts/easyforth-wrapper.js";

Forth((forthInstance) => {
  // once initialized
  let input = '';
  process.stdin.setEncoding('utf8');

  process.stdin.on('data', chunk => input += chunk);
  process.stdin.on('end', () => {
    const lines = input.split(/\r?\n/);
    forthInstance.readLines(lines, {
      outputCallback: (output) => process.stdout.write(output + '\n')
    }, () => {});
  });
});

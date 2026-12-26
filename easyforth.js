// easyforth.js
import Forth from './forth2/easyforth/javascripts/forth.js';

export default class EasyForth {
  constructor() {
    this.forth = new Forth();
  }

  run(code) {
    return this.forth.run(code);
  }
}

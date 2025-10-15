// // 公共工具函数

// // 格式化时间戳
// function formatTime(timestamp) {
//     const date = new Date(timestamp * 1000);
//     const year = date.getFullYear();
//     const month = String(date.getMonth() + 1).padStart(2, '0');
//     const day = String(date.getDate()).padStart(2, '0');
//     const hours = String(date.getHours()).padStart(2, '0');
//     const minutes = String(date.getMinutes()).padStart(2, '0');
    
//     return `${year}-${month}-${day} ${hours}:${minutes}`;
// }

// // 防抖函数 - 用于搜索等场景
// function debounce(func, wait) {
//     let timeout;
//     return function executedFunction(...args) {
//         const later = () => {
//             clearTimeout(timeout);
//             func(...args);
//         };
//         clearTimeout(timeout);
//         timeout = setTimeout(later, wait);
//     };
// }

// // 节流函数 - 用于滚动等场景
// function throttle(func, limit) {
//     let inThrottle;
//     return function(...args) {
//         if (!inThrottle) {
//             func.apply(this, args);
//             inThrottle = true;
//             setTimeout(() => inThrottle = false, limit);
//         }
//     };
// }

// // 复制到剪贴板
// function copyToClipboard(text) {
//     if (navigator.clipboard) {
//         navigator.clipboard.writeText(text).then(() => {
//             alert('已复制到剪贴板');
//         });
//     } else {
//         // 兼容旧浏览器
//         const textarea = document.createElement('textarea');
//         textarea.value = text;
//         document.body.appendChild(textarea);
//         textarea.select();
//         document.execCommand('copy');
//         document.body.removeChild(textarea);
//         alert('已复制到剪贴板');
//     }
// }